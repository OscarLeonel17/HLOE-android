package su.xash.engine;

import android.Manifest;
import android.annotation.SuppressLint;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.pm.PackageManager;
import android.content.res.AssetManager;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.os.storage.StorageManager;
import android.os.storage.StorageVolume;
import android.provider.Settings;
import android.provider.Settings.Secure;
import android.util.Log;
import android.view.DisplayCutout;
import android.view.KeyEvent;
import android.view.View;
import android.view.WindowInsets;
import android.view.WindowManager;
import android.widget.Toast;

import org.libsdl.app.SDLActivity;

import su.xash.engine.util.CrashReports;
import su.xash.engine.util.Prefs;
import su.xash.engine.util.SoftKeyboardPan;

import java.io.File;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.concurrent.CountDownLatch;
import java.util.concurrent.TimeUnit;

public class XashActivity extends SDLActivity {
	private boolean mUseVolumeKeys;
	private volatile float[] mWindowInsets = new float[4];
	private String mPackageName;
	private CountDownLatch mPermissionLatch;
	private static final int REQ_STORAGE_PERM = 1001;
	private static final int REQ_MANAGE_STORAGE = 1002;
	private static final String TAG = "XashActivity";

	private boolean hasStoragePermission() {
		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
			return Environment.isExternalStorageManager();
		}
		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
			return checkSelfPermission(Manifest.permission.READ_EXTERNAL_STORAGE) == PackageManager.PERMISSION_GRANTED
				&& checkSelfPermission(Manifest.permission.WRITE_EXTERNAL_STORAGE) == PackageManager.PERMISSION_GRANTED;
		}
		return true;
	}

	@Override
	protected void onCreate(Bundle savedInstanceState) {
		if (!hasStoragePermission()) {
			mPermissionLatch = new CountDownLatch(1);
		}

		super.onCreate(savedInstanceState);
		setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE);

		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
			getWindow().getAttributes().layoutInDisplayCutoutMode =
				WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
		}

		SoftKeyboardPan.assistActivity(this);

		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P && mSurface != null) {
			mSurface.setOnApplyWindowInsetsListener((view, insets) -> {
				updateWindowInsets(view, insets);
				return insets;
			});
			mSurface.addOnLayoutChangeListener((view, l, t, r, b, ol, ot, or, ob) ->
				updateWindowInsets(view, view.getRootWindowInsets()));
			mSurface.requestApplyInsets();
		}

		if (mPermissionLatch != null) {
			if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
				try {
					Toast.makeText(this, "Activa el permiso de archivos para leer tu SD", Toast.LENGTH_LONG).show();
					Intent intent = new Intent(Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION);
					intent.setData(Uri.parse("package:" + getPackageName()));
					startActivityForResult(intent, REQ_MANAGE_STORAGE);
				} catch (Exception e) {
					Log.w(TAG, "No se pudo abrir ajustes de almacenamiento", e);
					mPermissionLatch.countDown();
				}
			} else if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
				requestPermissions(
					new String[] {
						Manifest.permission.READ_EXTERNAL_STORAGE,
						Manifest.permission.WRITE_EXTERNAL_STORAGE
					},
					REQ_STORAGE_PERM
				);
			} else {
				mPermissionLatch.countDown();
			}
		}
	}

	@Override
	public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
		super.onRequestPermissionsResult(requestCode, permissions, grantResults);
		if (requestCode == REQ_STORAGE_PERM && mPermissionLatch != null) {
			mPermissionLatch.countDown();
		}
	}

	@Override
	protected void onActivityResult(int requestCode, int resultCode, Intent data) {
		super.onActivityResult(requestCode, resultCode, data);
		if (requestCode == REQ_MANAGE_STORAGE && mPermissionLatch != null) {
			mPermissionLatch.countDown();
		}
	}

	private float[] getWindowInsets() {
		return mWindowInsets;
	}

	private void updateWindowInsets(View surface, WindowInsets insets) {
		if (Build.VERSION.SDK_INT < Build.VERSION_CODES.P)
			return;
		if (insets == null || surface.getWidth() <= 0 || surface.getHeight() <= 0)
			return;

		int left = 0, top = 0, right = 0, bottom = 0;
		DisplayCutout cutout = insets.getDisplayCutout();
		if (cutout != null) {
			left = cutout.getSafeInsetLeft();
			top = cutout.getSafeInsetTop();
			right = cutout.getSafeInsetRight();
			bottom = cutout.getSafeInsetBottom();
		}

		float width = surface.getWidth(), height = surface.getHeight();
		mWindowInsets = new float[] { left / width, top / height, right / width, bottom / height };
	}

	@Override
	public void onDestroy() {
		super.onDestroy();
		System.exit(0);
	}

	@Override
	protected String[] getLibraries() {
		return new String[]{"SDL2", "xash"};
	}

	@SuppressLint("HardwareIds")
	private String getAndroidID() {
		return Secure.getString(getContentResolver(), Secure.ANDROID_ID);
	}

	@SuppressLint("ApplySharedPref")
	private void saveAndroidID(String id) {
		getSharedPreferences("xash_preferences", MODE_PRIVATE).edit().putString("xash_id", id).commit();
	}

	private String loadAndroidID() {
		return getSharedPreferences("xash_preferences", MODE_PRIVATE).getString("xash_id", "");
	}

	@Override
	public String getCallingPackage() {
		if (mPackageName != null) {
			return mPackageName;
		}
		return super.getCallingPackage();
	}

	private AssetManager getAssets(boolean isEngine) {
		AssetManager am = null;
		if (isEngine) {
			am = getAssets();
		} else {
			try {
				am = getPackageManager().getResourcesForApplication(getCallingPackage()).getAssets();
			} catch (Exception e) {
				Log.e(TAG, "Unable to load mod assets!");
				e.printStackTrace();
			}
		}
		return am;
	}

	private String[] getAssetsList(boolean isEngine, String path) {
		AssetManager am = getAssets(isEngine);
		try {
			return am.list(path);
		} catch (Exception e) {
			e.printStackTrace();
		}
		return new String[]{};
	}

	@Override
	public boolean dispatchKeyEvent(KeyEvent event) {
		if (SDLActivity.mBrokenLibraries) {
			return false;
		}

		int keyCode = event.getKeyCode();
		if (!mUseVolumeKeys) {
			if (keyCode == KeyEvent.KEYCODE_VOLUME_DOWN || keyCode == KeyEvent.KEYCODE_VOLUME_UP || keyCode == KeyEvent.KEYCODE_CAMERA || keyCode == KeyEvent.KEYCODE_ZOOM_IN || keyCode == KeyEvent.KEYCODE_ZOOM_OUT) {
				return false;
			}
		}

		return getWindow().superDispatchKeyEvent(event);
	}

	private static void appendStringExtra(StringBuilder sb, Intent intent, String key) {
		String value = intent.getStringExtra(key);
		if (value != null)
			sb.append("  ").append(key).append(" = ").append(value).append('\n');
	}

	private void recordLaunchInfo() {
		File pendingCrash = new File(getFilesDir(), "crashes/" + CrashReports.STACKTRACE_NAME);
		if (pendingCrash.exists() && pendingCrash.length() > 0)
			return;

		CrashReports.writeSystemInfo(this);

		Intent intent = getIntent();
		if (intent == null)
			return;

		StringBuilder sb = new StringBuilder();
		sb.append("Action: ").append(intent.getAction()).append('\n');
		sb.append("Data: ").append(intent.getDataString()).append('\n');
		sb.append("Calling package: ").append(getCallingPackage()).append('\n');
		sb.append("Extras:\n");
		appendStringExtra(sb, intent, "gamedir");
		appendStringExtra(sb, intent, "gamelibdir");
		appendStringExtra(sb, intent, "pakfile");
		appendStringExtra(sb, intent, "basedir");
		appendStringExtra(sb, intent, "package");
		appendStringExtra(sb, intent, "argv");
		sb.append("  usevolume = ").append(intent.getBooleanExtra("usevolume", false)).append('\n');
		String[] env = intent.getStringArrayExtra("env");
		if (env != null)
			sb.append("  env = ").append(Arrays.toString(env)).append('\n');

		CrashReports.writeIntentInfo(this, sb.toString());
	}

	private void addRootIfValid(List<File> roots, File dir) {
		if (dir != null && dir.isDirectory() && !roots.contains(dir)) {
			roots.add(dir);
		}
	}

	private List<File> getStorageRoots() {
		List<File> roots = new ArrayList<>();

		if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
			StorageManager sm = getSystemService(StorageManager.class);
			if (sm != null) {
				for (StorageVolume vol : sm.getStorageVolumes()) {
					addRootIfValid(roots, vol.getDirectory());
				}
			}
		}

		File[] extDirs = getExternalFilesDirs(null);
		if (extDirs != null) {
			for (File ext : extDirs) {
				if (ext == null) continue;
				String path = ext.getAbsolutePath();
				int idx = path.indexOf("/Android/data/");
				if (idx > 0) {
					addRootIfValid(roots, new File(path.substring(0, idx)));
				}
			}
		}

		File storageDir = new File("/storage");
		File[] storageList = storageDir.listFiles();
		if (storageList != null) {
			for (File vol : storageList) {
				if (vol.isDirectory() && !vol.getName().equals("self") && !vol.getName().equals("emulated")) {
					addRootIfValid(roots, vol);
				}
			}
		}

		addRootIfValid(roots, Environment.getExternalStorageDirectory());
		return roots;
	}

	private boolean hasDirGameFiles(File dir) {
		if (dir == null || !dir.isDirectory()) return false;
		return new File(dir, "liblist.gam").isFile()
			|| new File(dir, "pak0.pak").isFile()
			|| new File(dir, "halflife.wad").isFile()
			|| new File(dir, "cached.wad").isFile();
	}

	private boolean hasGameFiles(File candidate, String gamedir) {
		return hasDirGameFiles(new File(candidate, "valve"))
			|| hasDirGameFiles(new File(candidate, gamedir));
	}

	private File findGameBaseDir(String gamedir) {
		String[] subFolders = new String[] {
			"Android/data/su.xash.engine.test/files/xash",
			"Android/data/su.xash.engine.test/files",
			"Android/data/su.xash.engine/files/xash",
			"Android/data/su.xash.engine/files",
			"xash",
			"HLOE",
			"Android/data/" + getPackageName() + "/files/xash",
			"Android/data/" + getPackageName() + "/files"
		};

		for (File root : getStorageRoots()) {
			for (String sub : subFolders) {
				File candidate = new File(root, sub);
				if (hasGameFiles(candidate, gamedir)) {
					Log.i(TAG, "Juego encontrado en: " + candidate.getAbsolutePath());
					return candidate;
				}
			}
		}

		return null;
	}
	private boolean canWriteDir(File dir) {
		if (dir == null || !dir.isDirectory()) return false;
		File probe = null;
		try {
			probe = File.createTempFile(".hloe_write_test", null, dir);
			return probe.exists();
		} catch (IOException | SecurityException e) {
			return false;
		} finally {
			if (probe != null) probe.delete();
		}
	}

	@Override
	protected String[] getArguments() {
		if (mPermissionLatch != null) {
			try {
				mPermissionLatch.await(30, TimeUnit.SECONDS);
			} catch (InterruptedException ignored) {
			}
		}

		File crashDir = new File(getFilesDir(), "crashes");
		crashDir.mkdirs();
		nativeSetenv("XASH3D_CRASH_DIR", crashDir.getAbsolutePath());

		recordLaunchInfo();

		String gamedir = getIntent().getStringExtra("gamedir");
		if (gamedir == null) gamedir = "valve";
		nativeSetenv("XASH3D_GAME", gamedir);

		String gamelibdir = getIntent().getStringExtra("gamelibdir");
		if (gamelibdir == null) gamelibdir = getApplicationInfo().nativeLibraryDir;
		nativeSetenv("XASH3D_GAMELIBDIR", gamelibdir);

		String rodir = System.getenv("XASH3D_RODIR");
		String basedir = getIntent().getStringExtra("basedir");

		if (basedir == null) {
			File found = findGameBaseDir(gamedir);
			if (found != null) {
				if (canWriteDir(found)) {
					basedir = found.getAbsolutePath();
				} else {
					rodir = found.getAbsolutePath();
					File ownExt = getExternalFilesDir(null);
					File writableBase = (ownExt != null) ? ownExt : getFilesDir();
					new File(writableBase, gamedir).mkdirs();
					basedir = writableBase.getAbsolutePath();
				}
			} else {
				basedir = Prefs.getGamePath(this).getAbsolutePath();
			}
		}

		if (rodir == null) {
			rodir = getFilesDir().getAbsolutePath() + "/gamelibs";
		}
		nativeSetenv("XASH3D_RODIR", rodir);
		Log.i(TAG, "XASH3D_RODIR = " + rodir);
		Log.i(TAG, "XASH3D_BASEDIR = " + basedir);
		nativeSetenv("XASH3D_BASEDIR", basedir);

		String pakfile = getIntent().getStringExtra("pakfile");
		if (pakfile != null) nativeSetenv("XASH3D_EXTRAS_PAK2", pakfile);

		mUseVolumeKeys = getIntent().getBooleanExtra("usevolume", false);
		mPackageName = getIntent().getStringExtra("package");

		String[] env = getIntent().getStringArrayExtra("env");
		if (env != null) {
			for (int i = 0; i < env.length; i += 2)
				nativeSetenv(env[i], env[i + 1]);
		}

		String argv = getIntent().getStringExtra("argv");
		if (argv == null) argv = "-ref gles3compat -console -log";
		return argv.split(" ");
	}
}
