/* Every text the user sees, in every language. One row per text:
 *   X(name, 简体中文, 繁體中文, English, 日本語, 한국어, Français, Deutsch, Español)
 * Included several times with different X (lang.h: the numbers S_<name>; lang.c: the
 * texts; lang.inc: the numbers for the assembly). Each program has its own rows:
 * snipz.com (CONSOLE), the installer (SETUP), snipz.exe (neither).
 * A row's texts take the same % arguments in the same order. */

#if defined(CONSOLE)

X(HELP,
  "：又快又轻的截图工具\n"
  "\n"
  "  snipz                     启动（已启动就看状态）\n"
  "  snipz capture             开始截图，和按 F1 一样\n"
  "  snipz capture --full --out a.png        整个屏幕存成文件\n"
  "  snipz capture --rect 0,0,800,600        截这块区域到剪贴板\n"
  "  snipz pin [图片]          贴到屏幕，不给图片就贴剪贴板\n"
  "  snipz ocr                 框选一块区域识别文字，加 --copy 直接复制\n"
  "  snipz settings            打开首选项\n"
  "  snipz update              检查更新，加 --install 直接装上新版本\n"
  "  snipz status              看状态\n"
  "  snipz quit                退出\n"
  "\n"
  "小提示：\n"
  "  capture 还能加 --clip（复制）、--pin（贴图），可以一起用\n"
  "  start 可以临时换热键：--hotkey Ctrl+Alt+A（另有 --pin-hotkey、--toggle-hotkey）\n"
  "  start --gdi 用省内存的截屏方式，--dxgi 换回最快的\n"
  "  任何命令加 --json，输出给程序读\n"
  "\n"
  "退出码：0 成功，1 失败，2 参数不对，3 没在运行，4 没东西可贴，5 热键被占用\n",

  "：又快又輕的截圖工具\n"
  "\n"
  "  snipz                     啟動（已啟動就看狀態）\n"
  "  snipz capture             開始截圖，和按 F1 一樣\n"
  "  snipz capture --full --out a.png        整個螢幕存成檔案\n"
  "  snipz capture --rect 0,0,800,600        截這塊區域到剪貼簿\n"
  "  snipz pin [圖片]          貼到螢幕，不給圖片就貼剪貼簿\n"
  "  snipz ocr                 框選一塊區域辨識文字，加 --copy 直接複製\n"
  "  snipz settings            開啟偏好設定\n"
  "  snipz update              檢查更新，加 --install 直接裝上新版本\n"
  "  snipz status              看狀態\n"
  "  snipz quit                結束\n"
  "\n"
  "小提示：\n"
  "  capture 還能加 --clip（複製）、--pin（貼圖），可以一起用\n"
  "  start 可以臨時換快速鍵：--hotkey Ctrl+Alt+A（另有 --pin-hotkey、--toggle-hotkey）\n"
  "  start --gdi 用省記憶體的截圖方式，--dxgi 換回最快的\n"
  "  任何指令加 --json，輸出給程式讀\n"
  "\n"
  "結束代碼：0 成功，1 失敗，2 參數不對，3 沒在執行，4 沒東西可貼，5 快速鍵被佔用\n",

  ": fast, light screenshots\n"
  "\n"
  "  snipz                     start (shows the status if already running)\n"
  "  snipz capture             start a capture, like pressing F1\n"
  "  snipz capture --full --out a.png        save the whole screen to a file\n"
  "  snipz capture --rect 0,0,800,600        copy that area to the clipboard\n"
  "  snipz pin [image]         pin an image, or the clipboard without one\n"
  "  snipz ocr                 select an area and read its text; --copy copies it at once\n"
  "  snipz settings            open Settings\n"
  "  snipz update              check for updates; --install installs the new version\n"
  "  snipz status              show the status\n"
  "  snipz quit                quit\n"
  "\n"
  "Tips:\n"
  "  capture also takes --clip (copy) and --pin (pin), together if you like\n"
  "  start can set hotkeys for this run: --hotkey Ctrl+Alt+A (also --pin-hotkey, --toggle-hotkey)\n"
  "  start --gdi uses the low-memory capture mode, --dxgi goes back to the fastest\n"
  "  add --json to any command for output a program can read\n"
  "\n"
  "Exit codes: 0 ok, 1 failed, 2 bad arguments, 3 not running, 4 nothing to pin, 5 hotkey in use\n",

  "：軽くて速いスクリーンショットツール\n"
  "\n"
  "  snipz                     起動（起動済みなら状態を表示）\n"
  "  snipz capture             キャプチャ開始（F1 と同じ）\n"
  "  snipz capture --full --out a.png        画面全体をファイルに保存\n"
  "  snipz capture --rect 0,0,800,600        この範囲をクリップボードにコピー\n"
  "  snipz pin [画像]          画像をピン留め（省略時はクリップボード）\n"
  "  snipz ocr                 範囲を選んで文字を読み取る。--copy でそのままコピー\n"
  "  snipz settings            設定を開く\n"
  "  snipz update              更新を確認（--install で新バージョンをインストール）\n"
  "  snipz status              状態を表示\n"
  "  snipz quit                終了\n"
  "\n"
  "ヒント：\n"
  "  capture には --clip（コピー）と --pin（ピン留め）も付けられます（併用可）\n"
  "  start でホットキーを一時変更：--hotkey Ctrl+Alt+A（--pin-hotkey、--toggle-hotkey も）\n"
  "  start --gdi は省メモリ方式、--dxgi で最速の方式に戻します\n"
  "  どのコマンドも --json でプログラム向けの出力になります\n"
  "\n"
  "終了コード：0 成功、1 失敗、2 引数エラー、3 未起動、4 ピン留め対象なし、5 ホットキー使用中\n",

  ": 가볍고 빠른 화면 캡처 도구\n"
  "\n"
  "  snipz                     시작 (실행 중이면 상태 표시)\n"
  "  snipz capture             캡처 시작 (F1과 같음)\n"
  "  snipz capture --full --out a.png        전체 화면을 파일로 저장\n"
  "  snipz capture --rect 0,0,800,600        이 영역을 클립보드에 복사\n"
  "  snipz pin [이미지]        화면에 고정 (이미지가 없으면 클립보드)\n"
  "  snipz ocr                 영역을 선택해 텍스트 인식, --copy 는 바로 복사\n"
  "  snipz settings            설정 열기\n"
  "  snipz update              업데이트 확인 (--install로 새 버전 설치)\n"
  "  snipz status              상태 표시\n"
  "  snipz quit                종료\n"
  "\n"
  "팁:\n"
  "  capture에 --clip(복사), --pin(고정)을 함께 쓸 수 있습니다\n"
  "  start로 단축키를 임시 변경: --hotkey Ctrl+Alt+A (--pin-hotkey, --toggle-hotkey도 가능)\n"
  "  start --gdi는 메모리 절약 방식을 쓰고, --dxgi는 가장 빠른 방식으로 되돌립니다\n"
  "  어떤 명령이든 --json을 붙이면 프로그램용 출력이 됩니다\n"
  "\n"
  "종료 코드: 0 성공, 1 실패, 2 잘못된 인수, 3 실행 중 아님, 4 고정할 것 없음, 5 단축키 사용 중\n",

  " : des captures d'écran rapides et légères\n"
  "\n"
  "  snipz                     démarrer (ou afficher l'état si déjà lancé)\n"
  "  snipz capture             lancer une capture, comme avec F1\n"
  "  snipz capture --full --out a.png        enregistrer tout l'écran dans un fichier\n"
  "  snipz capture --rect 0,0,800,600        copier cette zone dans le presse-papiers\n"
  "  snipz pin [image]         épingler une image, sinon le presse-papiers\n"
  "  snipz ocr                 sélectionner une zone et lire son texte ; --copy le copie aussitôt\n"
  "  snipz settings            ouvrir les préférences\n"
  "  snipz update              chercher une mise à jour ; --install l'installe\n"
  "  snipz status              afficher l'état\n"
  "  snipz quit                quitter\n"
  "\n"
  "Astuces :\n"
  "  capture accepte aussi --clip (copier) et --pin (épingler), ensemble si besoin\n"
  "  start peut changer les raccourcis pour cette fois : --hotkey Ctrl+Alt+A (aussi --pin-hotkey, --toggle-hotkey)\n"
  "  start --gdi choisit la capture économe en mémoire, --dxgi revient à la plus rapide\n"
  "  ajoutez --json à une commande pour une sortie lisible par un programme\n"
  "\n"
  "Codes de sortie : 0 succès, 1 échec, 2 arguments invalides, 3 non lancé, 4 rien à épingler, 5 raccourci déjà pris\n",

  ": schnelles, schlankes Screenshot-Tool\n"
  "\n"
  "  snipz                     starten (zeigt den Status, wenn es schon läuft)\n"
  "  snipz capture             Aufnahme starten, wie mit F1\n"
  "  snipz capture --full --out a.png        ganzen Bildschirm in eine Datei speichern\n"
  "  snipz capture --rect 0,0,800,600        diesen Bereich in die Zwischenablage kopieren\n"
  "  snipz pin [Bild]          Bild anheften, ohne Bild die Zwischenablage\n"
  "  snipz ocr                 Bereich wählen und Text erkennen; --copy kopiert ihn sofort\n"
  "  snipz settings            Einstellungen öffnen\n"
  "  snipz update              nach Updates suchen; --install installiert die neue Version\n"
  "  snipz status              Status anzeigen\n"
  "  snipz quit                beenden\n"
  "\n"
  "Tipps:\n"
  "  capture kennt auch --clip (kopieren) und --pin (anheften), auch zusammen\n"
  "  start kann Tastenkürzel für diesen Lauf setzen: --hotkey Ctrl+Alt+A (auch --pin-hotkey, --toggle-hotkey)\n"
  "  start --gdi nimmt den sparsamen Aufnahmemodus, --dxgi wieder den schnellsten\n"
  "  mit --json liefert jeder Befehl eine Ausgabe für Programme\n"
  "\n"
  "Exitcodes: 0 ok, 1 Fehler, 2 falsche Argumente, 3 läuft nicht, 4 nichts zum Anheften, 5 Tastenkürzel belegt\n",

  ": capturas de pantalla rápidas y ligeras\n"
  "\n"
  "  snipz                     iniciar (o ver el estado si ya está en ejecución)\n"
  "  snipz capture             iniciar una captura, como con F1\n"
  "  snipz capture --full --out a.png        guardar toda la pantalla en un archivo\n"
  "  snipz capture --rect 0,0,800,600        copiar esa zona al portapapeles\n"
  "  snipz pin [imagen]        fijar una imagen o, sin ella, el portapapeles\n"
  "  snipz ocr                 seleccionar una zona y leer su texto; --copy lo copia al momento\n"
  "  snipz settings            abrir los ajustes\n"
  "  snipz update              buscar actualizaciones; --install instala la nueva versión\n"
  "  snipz status              ver el estado\n"
  "  snipz quit                salir\n"
  "\n"
  "Consejos:\n"
  "  capture también admite --clip (copiar) y --pin (fijar), juntos si quieres\n"
  "  start puede cambiar los atajos para esta vez: --hotkey Ctrl+Alt+A (también --pin-hotkey, --toggle-hotkey)\n"
  "  start --gdi usa el modo ligero, --dxgi vuelve al rápido\n"
  "  añade --json a cualquier comando para una salida legible por programas\n"
  "\n"
  "Códigos de salida: 0 correcto, 1 error, 2 argumentos incorrectos, 3 no iniciado, 4 nada que fijar, 5 atajo en uso\n")

X(NO_EXE,
  "找不到 snipz.exe，它必须和 snipz.com 放在同一个文件夹里\n",
  "找不到 snipz.exe，它必須和 snipz.com 放在同一個資料夾裡\n",
  "snipz.exe not found. It must be in the same folder as snipz.com\n",
  "snipz.exe が見つかりません。snipz.com と同じフォルダーに置いてください\n",
  "snipz.exe를 찾을 수 없습니다. snipz.com과 같은 폴더에 있어야 합니다\n",
  "snipz.exe introuvable. Il doit être dans le même dossier que snipz.com\n",
  "snipz.exe nicht gefunden. Es muss im selben Ordner wie snipz.com liegen\n",
  "No se encuentra snipz.exe. Debe estar en la misma carpeta que snipz.com\n")
X(CANNOT_START,
  "无法启动 snipz.exe\n", "無法啟動 snipz.exe\n", "Cannot start snipz.exe\n",
  "snipz.exe を起動できません\n", "snipz.exe를 시작할 수 없습니다\n",
  "Impossible de lancer snipz.exe\n", "snipz.exe lässt sich nicht starten\n",
  "No se puede iniciar snipz.exe\n")
X(START_FAILED,
  "snipz.exe 没有正常启动\n", "snipz.exe 沒有正常啟動\n", "snipz.exe did not start properly\n",
  "snipz.exe が正常に起動しませんでした\n", "snipz.exe가 제대로 시작되지 않았습니다\n",
  "snipz.exe n'a pas démarré correctement\n", "snipz.exe ist nicht richtig gestartet\n",
  "snipz.exe no se inició correctamente\n")
X(UPD_USAGE,
  "用法：snipz update [--install] [--json]\n", "用法：snipz update [--install] [--json]\n",
  "Usage: snipz update [--install] [--json]\n", "使い方：snipz update [--install] [--json]\n",
  "사용법: snipz update [--install] [--json]\n", "Usage : snipz update [--install] [--json]\n",
  "Aufruf: snipz update [--install] [--json]\n", "Uso: snipz update [--install] [--json]\n")
X(DOWNLOADING,
  "正在下载新版本...\n", "正在下載新版本...\n", "Downloading the new version...\n",
  "新バージョンをダウンロード中...\n", "새 버전 다운로드 중...\n",
  "Téléchargement de la nouvelle version...\n", "Neue Version wird heruntergeladen...\n",
  "Descargando la nueva versión...\n")
X(UPDATED,
  "已更新到 %s\n", "已更新到 %s\n", "Updated to %s\n", "%s に更新しました\n", "업데이트 완료: %s\n",
  "Mis à jour vers %s\n", "Auf %s aktualisiert\n", "Actualizado a %s\n")
X(NET_FAILED,
  "检查失败，请检查网络\n", "檢查失敗，請確認網路\n", "Check failed. Is the network up?\n",
  "確認に失敗しました。ネットワークを確認してください\n", "확인 실패. 네트워크를 확인하세요\n",
  "Échec de la recherche. Vérifiez le réseau\n", "Suche fehlgeschlagen. Netzwerk prüfen\n",
  "Error al buscar. Revisa la conexión\n")
X(UPD_FAILED,
  "更新失败，请稍后再试\n", "更新失敗，請稍後再試\n", "Update failed. Try again later\n",
  "更新に失敗しました。後でもう一度お試しください\n", "업데이트 실패. 나중에 다시 시도하세요\n",
  "Échec de la mise à jour. Réessayez plus tard\n", "Update fehlgeschlagen. Später erneut versuchen\n",
  "Error al actualizar. Inténtalo más tarde\n")
X(NEWER,
  "有新版本 %s（现在是 %s），运行 snipz update --install 安装\n",
  "有新版本 %s（現在是 %s），執行 snipz update --install 安裝\n",
  "New version %s (this is %s). Run snipz update --install to install it\n",
  "新バージョン %s があります（現在は %s）。snipz update --install でインストールできます\n",
  "새 버전 %s (현재 %s). snipz update --install로 설치하세요\n",
  "Nouvelle version %s (actuelle : %s). Lancez snipz update --install pour l'installer\n",
  "Neue Version %s (installiert: %s). Mit snipz update --install installieren\n",
  "Nueva versión %s (actual: %s). Ejecuta snipz update --install para instalarla\n")
X(NO_RELEASE,
  "还没有发布的版本\n", "還沒有發布的版本\n", "No release yet\n", "まだリリースがありません\n",
  "아직 공개된 버전이 없습니다\n", "Aucune version publiée\n", "Noch keine Version veröffentlicht\n",
  "Aún no hay versiones\n")
X(LATEST,
  "已是最新版本 %s\n", "已是最新版本 %s\n", "%s is the latest version\n", "%s は最新バージョンです\n",
  "최신 버전입니다 (%s)\n", "%s est la dernière version\n", "%s ist die neueste Version\n",
  "%s es la última versión\n")
X(NOT_RUNNING,
  "snipz 没有在运行\n", "snipz 沒有在執行\n", "snipz is not running\n",
  "snipz は起動していません\n", "snipz가 실행 중이 아닙니다\n", "snipz n'est pas lancé\n",
  "snipz läuft nicht\n", "snipz no está en ejecución\n")
X(NO_CONNECT,
  "无法连接 snipz 后台进程\n", "無法連線到 snipz 背景處理程序\n",
  "Cannot reach the snipz background process\n", "snipz のバックグラウンドプロセスに接続できません\n",
  "snipz 백그라운드 프로세스에 연결할 수 없습니다\n",
  "Impossible de joindre le processus d'arrière-plan de snipz\n",
  "Der Hintergrundprozess von snipz ist nicht erreichbar\n",
  "No se puede conectar con el proceso en segundo plano de snipz\n")

#elif defined(SETUP)

X(FONT, "Microsoft YaHei UI", "Microsoft JhengHei UI", "Segoe UI", "Yu Gothic UI", "Malgun Gothic", "Segoe UI",
  "Segoe UI", "Segoe UI")
X(S_CAPTION,
  "安装 snipz", "安裝 snipz", "Install snipz", "snipz のインストール", "snipz 설치",
  "Installer snipz", "snipz installieren", "Instalar snipz")
X(S_SUB,
  "极度轻量的快速截图贴图工具", "極度輕量的快速截圖貼圖工具", "A tiny, fast screenshot and pin tool",
  "超軽量で高速なスクリーンショット＆ピン留めツール", "아주 가볍고 빠른 화면 캡처, 고정 도구",
  "Captures et épingles, ultralégères et rapides", "Winzig und schnell: Screenshots und Pins",
  "Capturar y fijar, rápido y ultraligero")
X(S_PATH,
  "安装到 %s", "安裝到 %s", "Install to %s", "インストール先：%s", "설치 위치: %s", "Installer dans %s",
  "Installieren in %s", "Instalar en %s")
X(S_BROWSE,
  "更改位置…", "變更位置…", "Change folder…", "場所を変更…", "위치 변경…", "Changer le dossier…",
  "Ordner ändern…", "Cambiar carpeta…")
X(S_AUTOSTART,
  "开机启动", "開機啟動", "Start with Windows", "Windows 起動時に実行", "Windows 시작 시 실행",
  "Lancer au démarrage", "Mit Windows starten", "Iniciar con Windows")
X(S_OCR,
  "同时安装文字识别模块（另下载 12 MB）", "同時安裝文字辨識模組（另下載 12 MB）", "Also install text recognition (12 MB download)",
  "文字認識モジュールも導入 (12 MB ダウンロード)", "텍스트 인식 모듈도 설치 (12 MB 다운로드)",
  "Installer aussi la reconnaissance de texte (12 Mo)", "Texterkennung mitinstallieren (12 MB Download)",
  "Instalar también el reconocimiento de texto (12 MB)")
X(S_INSTALL, "安装", "安裝", "Install", "インストール", "설치", "Installer", "Installieren", "Instalar")
X(S_CANCEL, "取消", "取消", "Cancel", "キャンセル", "취소", "Annuler", "Abbrechen", "Cancelar")
X(S_DONE_OWN,
  "装好了，snipz 已在后台运行。", "裝好了，snipz 已在背景執行。",
  "Done. snipz is running in the background.", "完了しました。snipz はバックグラウンドで実行中です。",
  "설치 완료. snipz가 백그라운드에서 실행 중입니다.", "C'est prêt. snipz tourne en arrière-plan.",
  "Fertig. snipz läuft im Hintergrund.", "Listo. snipz se ejecuta en segundo plano.")
X(S_DONE,
  "装好了，按 F1 截图，按 F3 贴图。", "裝好了，按 F1 截圖，按 F3 貼圖。",
  "Done. Press F1 to capture, F3 to pin.", "完了しました。F1 でキャプチャ、F3 でピン留めできます。",
  "설치 완료. 캡처는 F1, 고정은 F3입니다.", "C'est prêt. F1 pour capturer, F3 pour épingler.",
  "Fertig. F1 zum Aufnehmen, F3 zum Anheften.", "Listo. F1 para capturar, F3 para fijar.")
X(S_FINISH, "完成", "完成", "Finish", "完了", "완료", "Terminer", "Fertig", "Finalizar")
X(S_FAILED,
  "安装失败：无法写入程序文件。", "安裝失敗：無法寫入程式檔案。",
  "Install failed: cannot write the program files.",
  "インストールに失敗しました。プログラムファイルを書き込めません。",
  "설치 실패: 프로그램 파일을 쓸 수 없습니다.",
  "Échec de l'installation : impossible d'écrire les fichiers du programme.",
  "Installation fehlgeschlagen: Programmdateien lassen sich nicht schreiben.",
  "Error al instalar: no se pueden escribir los archivos del programa.")
/* also the name of the Start menu shortcut (install.h) */
X(UNINST_TITLE,
  "卸载 snipz", "解除安裝 snipz", "Uninstall snipz", "snipz のアンインストール", "snipz 제거",
  "Désinstaller snipz", "snipz deinstallieren", "Desinstalar snipz")

#else

/* the font of every window and of the text drawn on screenshots and pins */
X(FONT, "Microsoft YaHei UI", "Microsoft JhengHei UI", "Segoe UI", "Yu Gothic UI", "Malgun Gothic", "Segoe UI",
  "Segoe UI", "Segoe UI")

/* ---- replies to commands (main.c) ---- */
X(ERR_MISSING_VALUE,
  "%s 后面缺少参数值\n", "%s 後面缺少參數值\n", "%s needs a value\n", "%s に値がありません\n",
  "%s 뒤에 값이 없습니다\n", "%s : valeur manquante\n", "%s braucht einen Wert\n", "%s necesita un valor\n")
X(ERR_UNKNOWN_ARG,
  "不认识的参数：%s（用 snipz help 查看用法）\n", "未知的參數：%s（用 snipz help 查看用法）\n",
  "Unknown option: %s (see snipz help)\n", "不明なオプション：%s（使い方は snipz help）\n",
  "알 수 없는 옵션: %s (snipz help 참고)\n", "Option inconnue : %s (voir snipz help)\n",
  "Unbekannte Option: %s (siehe snipz help)\n", "Opción desconocida: %s (ver snipz help)\n")
X(ERR_BAD_HOTKEY,
  "无法识别的热键：%s（例：F1、Ctrl+Alt+A、Shift+F3、none）\n",
  "無法辨識的快速鍵：%s（例：F1、Ctrl+Alt+A、Shift+F3、none）\n",
  "Bad hotkey: %s (e.g. F1, Ctrl+Alt+A, Shift+F3, none)\n",
  "無効なホットキー：%s（例：F1、Ctrl+Alt+A、Shift+F3、none）\n",
  "잘못된 단축키: %s (예: F1, Ctrl+Alt+A, Shift+F3, none)\n",
  "Raccourci invalide : %s (ex. F1, Ctrl+Alt+A, Shift+F3, none)\n",
  "Ungültiges Tastenkürzel: %s (z. B. F1, Ctrl+Alt+A, Shift+F3, none)\n",
  "Atajo no válido: %s (p. ej. F1, Ctrl+Alt+A, Shift+F3, none)\n")
X(ERR_GDI_DXGI,
  "--gdi 和 --dxgi 只能选一个\n", "--gdi 和 --dxgi 只能選一個\n", "Use --gdi or --dxgi, not both\n",
  "--gdi と --dxgi は同時に使えません\n", "--gdi와 --dxgi는 함께 쓸 수 없습니다\n",
  "--gdi ou --dxgi, pas les deux\n", "Nur --gdi oder --dxgi, nicht beides\n", "Usa --gdi o --dxgi, no ambos\n")
/* status: the hotkey labels in the order of HK_*, at most 15 columns wide */
X(ST_HK_CAPTURE,
  "截图热键", "截圖快速鍵", "Capture key", "キャプチャキー", "캡처 단축키", "Touche capture", "Aufnahmetaste",
  "Atajo capturar")
X(ST_HK_QUICK,
  "快速截屏热键", "快速截圖快速鍵", "Quick capture", "クイック撮影", "빠른 캡처", "Capture rapide", "Schnellaufnahme",
  "Captura rápida")
X(ST_HK_PIN,
  "贴图热键", "貼圖快速鍵", "Pin key", "ピン留めキー", "고정 단축키", "Touche épingle", "Pin-Taste",
  "Atajo fijar")
X(ST_HK_TOGGLE,
  "显示/隐藏贴图", "隱藏/顯示貼圖", "Show/hide pins", "ピン表示切替", "고정 표시/숨김", "Voir/masquer",
  "Pins ein/aus", "Ver/ocultar")
X(ST_HK_OCR, "识别文字热键", "辨識文字快速鍵", "Read text key", "文字認識キー", "인식 단축키", "Touche texte", "Texttaste", "Atajo texto")
X(ST_HK_OCRCOPY, "复制文字热键", "複製文字快速鍵", "Copy text key", "文字コピーキー", "복사 단축키", "Touche copie", "Kopiertaste",
  "Atajo copiar")
X(ST_RUNNING,
  "snipz %s 正在后台运行（PID %lu）\n", "snipz %s 正在背景執行（PID %lu）\n",
  "snipz %s is running (PID %lu)\n", "snipz %s 実行中（PID %lu）\n", "snipz %s 실행 중 (PID %lu)\n",
  "snipz %s est lancé (PID %lu)\n", "snipz %s läuft (PID %lu)\n", "snipz %s en ejecución (PID %lu)\n")
X(UNSET, "未设置", "未設定", "None", "未設定", "없음", "Aucun", "Nicht belegt", "Sin asignar")
X(ST_HK_FAILED,
  "（注册失败：可能已被其他程序占用）", "（註冊失敗：可能已被其他程式佔用）",
  " (failed: another app may be using it)", "（登録失敗：他のアプリが使用中かもしれません）",
  " (등록 실패: 다른 앱이 사용 중일 수 있음)", " (échec : peut-être pris par une autre appli)",
  " (fehlgeschlagen: evtl. von anderer App belegt)", " (falló: puede que lo use otra app)")
X(ST_BACKEND,
  "截屏方式", "截圖方式", "Capture mode", "キャプチャ方式", "캡처 방식", "Mode capture", "Aufnahmemodus",
  "Modo de captura")
X(ST_DXGI,
  "DXGI 显卡直读", "DXGI 顯示卡直讀", "DXGI (GPU)", "DXGI（GPU 直接取得）", "DXGI (GPU)", "DXGI (GPU)",
  "DXGI (GPU)", "DXGI (GPU)")
X(ST_DXGI_STARTING,
  "DXGI 初始化中", "DXGI 初始化中", "DXGI starting", "DXGI 初期化中", "DXGI 초기화 중", "DXGI démarre",
  "DXGI startet", "Iniciando DXGI")
X(ST_PINS, "贴图数量", "貼圖數量", "Pins", "ピンの数", "고정 이미지 수", "Épingles", "Pins", "Fijadas")
X(ST_LAST,
  "上次截图", "上次截圖", "Last capture", "前回", "마지막 캡처", "Dernière fois", "Letzte Aufnahme",
  "Última captura")
/* "<1> 12.3 <2> 4.5 <3> 6.7 <4>" */
X(ST_LAST_1,
  "热键到画面出现 ", "快速鍵到畫面出現 ", "key to screen ", "キーから表示まで ", "키 입력부터 표시까지 ",
  "de la touche à l'écran ", "Taste bis Bild ", "de tecla a pantalla ")
X(ST_LAST_2, " ms（抓屏 ", " ms（擷取 ", " ms (grab ", " ms（取得 ", " ms (캡처 ", " ms (capture ", " ms (Erfassen ",
  " ms (captura ")
X(ST_LAST_3, "，绘制 ", "，繪製 ", ", draw ", "、描画 ", ", 그리기 ", ", dessin ", ", Zeichnen ", ", dibujo ")
X(ST_LAST_4, "）\n", "）\n", ")\n", "）\n", ")\n", ")\n", ")\n", ")\n")
/* tray icon tooltip */
X(TRAY_CAPTURE,
  "\n截屏 %s", "\n截圖 %s", "\nCapture %s", "\nキャプチャ %s", "\n캡처 %s", "\nCapturer %s", "\nAufnehmen %s",
  "\nCapturar %s")
X(TRAY_PIN,
  "\n贴图 %s", "\n貼圖 %s", "\nPin %s", "\nピン留め %s", "\n고정 %s", "\nÉpingler %s", "\nAnheften %s",
  "\nFijar %s")
X(UPD_BALLOON_TITLE,
  "snipz 有新版本", "snipz 有新版本", "snipz update", "snipz の新バージョン", "snipz 새 버전",
  "Mise à jour de snipz", "snipz-Update", "Actualización de snipz")
X(UPD_BALLOON_TEXT,
  "%s 已发布，点这里更新。", "%s 已發布，點這裡更新。", "%s is out. Click to update.",
  "%s が公開されました。クリックで更新できます。", "%s 출시. 클릭하여 업데이트하세요.",
  "%s est disponible. Cliquez pour mettre à jour.", "%s ist da. Zum Aktualisieren klicken.",
  "%s disponible. Haz clic para actualizar.")
X(CAP_FAILED,
  "截屏失败\n", "截圖失敗\n", "Capture failed\n", "キャプチャに失敗しました\n", "캡처 실패\n",
  "Échec de la capture\n", "Aufnahme fehlgeschlagen\n", "Error al capturar\n")
X(CAP_OUTSIDE,
  "区域不在屏幕范围内\n", "區域不在螢幕範圍內\n", "The area is off screen\n", "範囲が画面の外です\n",
  "영역이 화면 밖입니다\n", "Zone hors de l'écran\n", "Bereich liegt außerhalb des Bildschirms\n",
  "Zona fuera de la pantalla\n")
X(NO_MEMORY,
  "内存不足\n", "記憶體不足\n", "Out of memory\n", "メモリ不足\n", "메모리 부족\n", "Mémoire insuffisante\n",
  "Zu wenig Speicher\n", "Memoria insuficiente\n")
/* "<1> 4.5 <2>" */
X(CAP_DONE_1,
  "已截取 %d×%d（抓屏 ", "已截圖 %d×%d（擷取 ", "Captured %d×%d (grab ", "%d×%d をキャプチャしました（取得 ",
  "%d×%d 캡처됨 (캡처 ", "Capturé %d×%d (capture ", "%d×%d aufgenommen (Erfassen ", "Capturado %d×%d (captura ")
X(CAP_DONE_2, " ms）\n", " ms）\n", " ms)\n", " ms）\n", " ms)\n", " ms)\n", " ms)\n", " ms)\n")
X(SAVED,
  "已保存：%s\n", "已儲存：%s\n", "Saved: %s\n", "保存しました：%s\n", "저장됨: %s\n", "Enregistré : %s\n",
  "Gespeichert: %s\n", "Guardado: %s\n")
X(SAVE_FAILED,
  "保存失败：%s\n", "儲存失敗：%s\n", "Save failed: %s\n", "保存に失敗しました：%s\n", "저장 실패: %s\n",
  "Échec de l'enregistrement : %s\n", "Speichern fehlgeschlagen: %s\n", "Error al guardar: %s\n")
X(COPIED,
  "已复制到剪贴板\n", "已複製到剪貼簿\n", "Copied to the clipboard\n", "クリップボードにコピーしました\n",
  "클립보드에 복사됨\n", "Copié dans le presse-papiers\n", "In die Zwischenablage kopiert\n",
  "Copiado al portapapeles\n")
X(COPY_FAILED,
  "复制到剪贴板失败\n", "複製到剪貼簿失敗\n", "Copy to the clipboard failed\n",
  "クリップボードへのコピーに失敗しました\n", "클립보드 복사 실패\n", "Échec de la copie\n",
  "Kopieren fehlgeschlagen\n", "Error al copiar\n")
X(PINNED,
  "已贴到屏幕\n", "已貼到螢幕\n", "Pinned to the screen\n", "画面にピン留めしました\n", "화면에 고정됨\n",
  "Épinglé à l'écran\n", "Angeheftet\n", "Fijado en pantalla\n")
X(PIN_FAILED,
  "贴图失败\n", "貼圖失敗\n", "Pin failed\n", "ピン留めに失敗しました\n", "고정 실패\n",
  "Échec de l'épinglage\n", "Anheften fehlgeschlagen\n", "Error al fijar\n")
X(CAPTURING,
  "正在截图中\n", "正在截圖\n", "A capture is in progress\n", "キャプチャ中です\n", "캡처 중입니다\n",
  "Capture en cours\n", "Eine Aufnahme läuft bereits\n", "Captura en curso\n")
X(ERR_NEED_RECT,
  "--out / --clip / --pin 需要和 --rect 或 --full 一起用\n",
  "--out / --clip / --pin 需要和 --rect 或 --full 一起用\n",
  "--out / --clip / --pin need --rect or --full\n", "--out / --clip / --pin には --rect か --full が必要です\n",
  "--out / --clip / --pin은 --rect 또는 --full과 함께 써야 합니다\n",
  "--out / --clip / --pin exigent --rect ou --full\n", "--out / --clip / --pin brauchen --rect oder --full\n",
  "--out / --clip / --pin requieren --rect o --full\n")
X(CAP_CANNOT,
  "无法开始截图\n", "無法開始截圖\n", "Cannot start a capture\n", "キャプチャを開始できません\n",
  "캡처를 시작할 수 없습니다\n", "Impossible de lancer la capture\n", "Aufnahme lässt sich nicht starten\n",
  "No se puede iniciar la captura\n")
X(ERR_RECT,
  "--rect 的格式是 X,Y,宽,高，例如 --rect 0,0,800,600\n", "--rect 的格式是 X,Y,寬,高，例如 --rect 0,0,800,600\n",
  "--rect takes X,Y,width,height, e.g. --rect 0,0,800,600\n",
  "--rect の形式は X,Y,幅,高さ です（例：--rect 0,0,800,600）\n",
  "--rect 형식은 X,Y,너비,높이입니다 (예: --rect 0,0,800,600)\n",
  "--rect attend X,Y,largeur,hauteur, ex. --rect 0,0,800,600\n",
  "--rect erwartet X,Y,Breite,Höhe, z. B. --rect 0,0,800,600\n",
  "--rect usa X,Y,ancho,alto, p. ej. --rect 0,0,800,600\n")
X(ERR_READ_IMAGE,
  "无法读取图片：%s\n", "無法讀取圖片：%s\n", "Cannot read the image: %s\n", "画像を読み込めません：%s\n",
  "이미지를 읽을 수 없습니다: %s\n", "Image illisible : %s\n", "Bild nicht lesbar: %s\n",
  "No se puede leer la imagen: %s\n")
X(CLIP_EMPTY,
  "剪贴板里没有图片或文字\n", "剪貼簿裡沒有圖片或文字\n", "No image or text in the clipboard\n",
  "クリップボードに画像もテキストもありません\n", "클립보드에 이미지나 텍스트가 없습니다\n",
  "Ni image ni texte dans le presse-papiers\n", "Kein Bild oder Text in der Zwischenablage\n",
  "No hay imagen ni texto en el portapapeles\n")
/* the same while text is not pinned (G_PIN_TEXT off) */
X(CLIP_NO_IMAGE,
  "剪贴板里没有图片\n", "剪貼簿裡沒有圖片\n", "No image in the clipboard\n", "クリップボードに画像がありません\n",
  "클립보드에 이미지가 없습니다\n", "Aucune image dans le presse-papiers\n", "Kein Bild in der Zwischenablage\n",
  "No hay ninguna imagen en el portapapeles\n")
X(CLIP_FAILED,
  "读取剪贴板失败\n", "讀取剪貼簿失敗\n", "Cannot read the clipboard\n", "クリップボードを読み取れません\n",
  "클립보드를 읽을 수 없습니다\n", "Presse-papiers illisible\n", "Zwischenablage nicht lesbar\n",
  "No se puede leer el portapapeles\n")
X(PIN_DONE,
  "已贴图 %d×%d\n", "已貼圖 %d×%d\n", "Pinned %d×%d\n", "%d×%d をピン留めしました\n", "%d×%d 고정됨\n",
  "Épinglé %d×%d\n", "%d×%d angeheftet\n", "Fijado %d×%d\n")
X(QUIT_DONE,
  "snipz 已退出\n", "snipz 已結束\n", "snipz has quit\n", "snipz を終了しました\n",
  "snipz 종료됨\n", "snipz est fermé\n", "snipz beendet\n", "snipz se ha cerrado\n")
X(ERR_SETTINGS,
  "无法打开首选项\n", "無法開啟偏好設定\n", "Cannot open Settings\n", "設定を開けません\n",
  "설정을 열 수 없습니다\n", "Impossible d'ouvrir les préférences\n", "Einstellungen lassen sich nicht öffnen\n",
  "No se pueden abrir los ajustes\n")
X(ERR_UNKNOWN_CMD,
  "不认识的命令：%s（用 snipz help 查看用法）\n", "未知的指令：%s（用 snipz help 查看用法）\n",
  "Unknown command: %s (see snipz help)\n", "不明なコマンド：%s（使い方は snipz help）\n",
  "알 수 없는 명령: %s (snipz help 참고)\n", "Commande inconnue : %s (voir snipz help)\n",
  "Unbekannter Befehl: %s (siehe snipz help)\n", "Comando desconocido: %s (ver snipz help)\n")

/* ---- tray menu ---- */
X(M_CAPTURE, "截屏", "截圖", "Capture", "キャプチャ", "캡처", "Capturer", "Aufnehmen", "Capturar")
X(M_PIN, "贴图", "貼圖", "Pin", "ピン留め", "고정", "Épingler", "Anheften", "Fijar")
X(M_SHOW_PINS,
  "显示所有贴图", "顯示所有貼圖", "Show all pins", "すべてのピンを表示", "고정 이미지 모두 표시",
  "Afficher les épingles", "Alle Pins einblenden", "Mostrar las fijadas")
X(M_HIDE_PINS,
  "隐藏所有贴图", "隱藏所有貼圖", "Hide all pins", "すべてのピンを隠す", "고정 이미지 모두 숨기기",
  "Masquer les épingles", "Alle Pins ausblenden", "Ocultar las fijadas")
X(M_CLOSE_PINS,
  "关闭所有贴图", "關閉所有貼圖", "Close all pins", "すべてのピンを閉じる", "고정 이미지 모두 닫기",
  "Fermer les épingles", "Alle Pins schließen", "Cerrar las fijadas")
X(M_SETTINGS, "首选项...", "偏好設定...", "Settings...", "設定...", "설정...", "Préférences...",
  "Einstellungen...", "Ajustes...")
X(M_HELP, "帮助", "說明", "Help", "ヘルプ", "도움말", "Aide", "Hilfe", "Ayuda")
X(M_UPDATE,
  "检查更新", "檢查更新", "Check for updates", "更新を確認", "업데이트 확인", "Rechercher des mises à jour",
  "Nach Updates suchen", "Buscar actualizaciones")
X(M_ABOUT,
  "关于 snipz", "關於 snipz", "About snipz", "snipz について", "snipz 정보",
  "À propos de snipz", "Über snipz", "Acerca de snipz")
X(M_EXIT, "退出", "結束", "Quit", "終了", "종료", "Quitter", "Beenden", "Salir")
X(TAGLINE,
  "轻量、快速的截图与贴图工具", "輕量、快速的截圖與貼圖工具", "A light, fast screenshot and pin tool",
  "軽くて速いスクリーンショット＆ピン留めツール", "가볍고 빠른 화면 캡처, 고정 도구",
  "Captures et épingles, légères et rapides", "Schlank und schnell: Screenshots und Pins",
  "Capturar y fijar, rápido y ligero")
X(HK_WARN_1,
  "有热键注册失败，可能已被其他程序（比如 Snipaste）占用：\n\n",
  "有快速鍵註冊失敗，可能已被其他程式（例如 Snipaste）佔用：\n\n",
  "Some hotkeys could not be registered. Another app (Snipaste, say) may be using them:\n\n",
  "登録できないホットキーがあります。他のアプリ（Snipaste など）が使用中かもしれません：\n\n",
  "일부 단축키를 등록하지 못했습니다. 다른 앱(예: Snipaste)이 사용 중일 수 있습니다:\n\n",
  "Raccourcis indisponibles, peut-être pris par une autre appli (Snipaste, par exemple) :\n\n",
  "Einige Tastenkürzel sind schon belegt, evtl. von einer anderen App (etwa Snipaste):\n\n",
  "No se pudieron registrar algunos atajos. Puede que otra app (como Snipaste) los use:\n\n")
X(HK_WARN_2,
  "\n可以在托盘图标的首选项里换一个。", "\n可以在系統匣圖示的偏好設定裡換一個。",
  "\nChange them in Settings, from the tray icon.", "\nトレイアイコンの設定から変更できます。",
  "\n트레이 아이콘의 설정에서 바꿀 수 있습니다.",
  "\nChangez-les dans les préférences, depuis l'icône de la zone de notification.",
  "\nÄndern lassen sie sich in den Einstellungen über das Tray-Symbol.",
  "\nCámbialos en los ajustes, desde el icono de la bandeja.")

/* ---- preferences (settings.c, snipz.rc) ---- */
X(SETTINGS_TITLE,
  "snipz 首选项", "snipz 偏好設定", "snipz Settings", "snipz 設定", "snipz 설정",
  "Préférences de snipz", "snipz-Einstellungen", "Ajustes de snipz")
X(SHORTCUTS_TITLE,
  "snipz 快捷键", "snipz 快速鍵", "snipz Shortcuts", "snipz ショートカット", "snipz 단축키",
  "Raccourcis de snipz", "snipz-Tastenkürzel", "Atajos de snipz")
/* the tabs, in the order of PG_* */
X(TAB_GENERAL, "常规", "一般", "General", "全般", "일반", "Général", "Allgemein", "General")
X(TAB_CAPTURE, "截屏", "截圖", "Capture", "キャプチャ", "캡처", "Capture", "Aufnahme", "Captura")
X(TAB_HOTKEYS, "控制", "快速鍵", "Hotkeys", "ホットキー", "단축키", "Raccourcis", "Tasten", "Atajos")
X(TAB_UPDATE, "更新", "更新", "Update", "更新", "업데이트", "Mise à jour", "Update", "Actualización")
X(TAB_OCR, "文字识别", "文字辨識", "OCR", "OCR", "OCR", "OCR", "OCR", "OCR")
X(TAB_ABOUT, "关于", "關於", "About", "情報", "정보", "À propos", "Info", "Acerca de")
X(G_AUTOSTART,
  "开机启动", "開機啟動", "Start with Windows", "Windows 起動時に実行", "Windows 시작 시 실행",
  "Lancer au démarrage", "Mit Windows starten", "Iniciar con Windows")
X(G_TRAY,
  "显示托盘图标", "顯示系統匣圖示", "Show the tray icon", "トレイアイコンを表示", "트레이 아이콘 표시",
  "Icône dans la zone de notification", "Tray-Symbol anzeigen", "Mostrar el icono de la bandeja")
X(G_TRAY_HIDDEN,
  "托盘图标已隐藏 打开首选项的方法：\n\t1- 再次运行snipz.exe\n\t2- 贴图时 右键菜单打开首选项",
  "系統匣圖示已隱藏 開啟偏好設定的方法：\n\t1- 再次執行snipz.exe\n\t2- 貼圖時 右鍵選單開啟偏好設定",
  "The tray icon is hidden. To open Settings:\n\t1- Start snipz.exe again\n\t2- Right-click a pin and choose Settings",
  "トレイアイコンを非表示にしました。設定を開く方法：\n\t1- snipz.exe をもう一度起動する\n\t2- ピン留めを右クリックして設定を開く",
  "트레이 아이콘을 숨겼습니다. 설정을 여는 방법:\n\t1- snipz.exe를 다시 실행\n\t2- 고정 이미지를 마우스 오른쪽 버튼으로 클릭하고 설정 선택",
  "L'icône est masquée. Pour ouvrir les préférences :\n\t1- Relancez snipz.exe\n\t2- Clic droit sur une épingle, puis Préférences",
  "Das Tray-Symbol ist ausgeblendet. So öffnen Sie die Einstellungen:\n\t1- snipz.exe erneut starten\n\t2- Rechtsklick auf einen Pin, dann Einstellungen",
  "El icono está oculto. Para abrir los ajustes:\n\t1- Vuelve a iniciar snipz.exe\n\t2- Clic derecho en una imagen fijada y elige Ajustes")
X(G_PIN_TOP,
  "贴图置顶", "貼圖置頂", "Keep pins on top", "ピンを常に手前に表示", "고정 이미지를 항상 위에",
  "Épingles toujours au premier plan", "Pins immer im Vordergrund", "Imágenes fijadas siempre visibles")
X(G_PIN_TEXT,
  "剪贴板文字贴图", "剪貼簿文字貼圖", "Pin clipboard text", "クリップボードのテキストをピン留めする",
  "클립보드의 텍스트 고정", "Épingler le texte du presse-papiers", "Text aus der Zwischenablage anheften",
  "Fijar el texto del portapapeles")
X(G_LANG, "语言:", "語言:", "Language:", "言語:", "언어:", "Langue :", "Sprache:", "Idioma:")
X(G_LANG_AUTO, "自动（%s）", "自動（%s）", "Auto (%s)", "自動（%s）", "자동 (%s)", "Auto (%s)", "Automatisch (%s)",
  "Automático (%s)")
X(G_THEME, "工具栏主题:", "工具列主題:", "Toolbar theme:", "ツールバーのテーマ:", "도구 모음 테마:", "Thème de la barre :",
  "Design der Leiste:", "Tema de la barra:")
X(G_THEME_AUTO, "跟随系统", "跟隨系統", "Same as Windows", "Windows に合わせる", "Windows 설정 따름", "Comme Windows",
  "Wie Windows", "Como Windows")
X(G_THEME_LIGHT, "浅色", "淺色", "Light", "ライト", "밝게", "Clair", "Hell", "Claro")
X(G_THEME_DARK, "深色", "深色", "Dark", "ダーク", "어둡게", "Sombre", "Dunkel", "Oscuro")
X(G_INI_GROUP,
  "配置文件存储位置", "設定檔位置", "Settings file", "設定ファイルの場所", "설정 파일 위치",
  "Fichier de réglages", "Einstellungsdatei", "Archivo de ajustes")
X(G_PATH, "路径:", "路徑:", "Path:", "パス:", "경로:", "Chemin :", "Pfad:", "Ruta:")
X(G_OPEN_DIR,
  "打开所在文件夹", "開啟資料夾", "Open folder", "フォルダーを開く", "폴더 열기", "Ouvrir le dossier",
  "Ordner öffnen", "Abrir carpeta")
X(G_OPEN_INI, "打开", "開啟", "Open", "開く", "열기", "Ouvrir", "Öffnen", "Abrir")
X(DEFAULTS, "恢复默认", "還原預設值", "Reset", "既定に戻す", "기본값 복원", "Réinitialiser", "Zurücksetzen",
  "Restablecer")
X(C_MODE, "截屏方式:", "截圖方式:", "Mode:", "方式:", "방식:", "Mode :", "Modus:", "Modo:")
X(C_DXGI, "极速（DXGI）", "極速（DXGI）", "Fast (DXGI)", "高速（DXGI）", "고속 (DXGI)", "Rapide (DXGI)",
  "Schnell (DXGI)", "Rápido (DXGI)")
X(C_GDI, "省内存（GDI）", "省記憶體（GDI）", "Low memory (GDI)", "省メモリ（GDI）", "메모리 절약 (GDI)",
  "Économe (GDI)", "Sparsam (GDI)", "Ligero (GDI)")
/* the tooltips of the two ways to capture */
X(C_DXGI_TIP,
  "直接读取显卡画面，常驻约 50 MB 驱动内存。", "直接讀取顯示卡畫面，驅動程式約佔 50 MB 記憶體。",
  "Reads the screen from the GPU and keeps about 50 MB of driver memory.",
  "GPU から画面を直接取得します。ドライバーが常時約 50 MB を使います。",
  "GPU에서 화면을 직접 읽으며 드라이버가 약 50MB를 계속 씁니다.",
  "Lit l'écran depuis le GPU, le pilote occupe environ 50 Mo.",
  "Liest das Bild von der GPU und belegt dauerhaft etwa 50 MB Treiberspeicher.",
  "Lee la pantalla desde la GPU y ocupa unos 50 MB de memoria del controlador.")
X(C_GDI_TIP,
  "不占额外内存，多屏高分辨率时会慢一些。", "不佔額外記憶體，多螢幕高解析度時會慢一些。",
  "Keeps no extra memory, but is a little slower on big screens.",
  "追加メモリは使いませんが、高解像度のマルチモニターでは少し遅くなります。",
  "추가 메모리는 없지만 고해상도 다중 모니터에서는 조금 느립니다.",
  "Aucune mémoire en plus, mais un peu plus lent sur de grands écrans.",
  "Kein zusätzlicher Speicher, aber auf großen Bildschirmen etwas langsamer.",
  "Sin memoria extra, pero algo más lento en pantallas grandes.")
/* what a capture offers under the mouse, in the order of DETECT_* */
X(C_DETECT, "自动识别:", "自動辨識:", "Detect:", "自動検出:", "자동 감지:", "Détection :", "Erkennung:", "Detección:")
X(C_DETECT_CONTROLS,
  "窗口和控件", "視窗和控制項", "Windows and controls", "ウィンドウとコントロール", "창과 컨트롤",
  "Fenêtres et contrôles", "Fenster und Steuerelemente", "Ventanas y controles")
X(C_DETECT_WINDOWS, "仅窗口", "僅視窗", "Windows only", "ウィンドウのみ", "창만", "Fenêtres seulement", "Nur Fenster",
  "Solo ventanas")
X(C_DETECT_ELEMENTS,
  "窗口和界面元素", "視窗和介面元素", "Windows and UI elements", "ウィンドウと UI 要素", "창과 UI 요소",
  "Fenêtres et éléments d'interface", "Fenster und Oberflächenelemente", "Ventanas y elementos de interfaz")
X(C_EXIT_ASK,
  "退出截屏时提示", "結束截圖時提示", "Ask before leaving a capture", "キャプチャ終了時に確認する", "캡처를 종료할 때 확인",
  "Demander avant de quitter une capture", "Vor dem Verlassen einer Aufnahme fragen",
  "Preguntar antes de salir de una captura")
X(C_SAVE_DIR,
  "默认保存位置", "預設儲存位置", "Default save location", "既定の保存先", "기본 저장 위치",
  "Dossier d'enregistrement par défaut", "Standardspeicherort", "Carpeta de guardado predeterminada")
X(C_CHANGE, "更改…", "變更…", "Change…", "変更…", "변경…", "Changer…", "Ändern…", "Cambiar…")
X(C_NAME, "文件名格式:", "檔案名稱格式:", "File name format:", "ファイル名の形式:", "파일 이름 형식:", "Format du nom :",
  "Dateinamenformat:", "Formato del nombre:")
X(C_ALSO_SAVE,
  "截图时同时保存文件", "截圖時同時儲存檔案", "Also save each capture as a file", "キャプチャ時にファイルにも保存する",
  "캡처할 때 파일로도 저장", "Enregistrer aussi chaque capture dans un fichier",
  "Aufnahmen zusätzlich als Datei speichern", "Guardar también cada captura en un archivo")
/* the question itself (main.c): its text, its box, its button */
X(LEAVE_ASK,
  "确认退出本次截屏？", "確定要結束這次截圖嗎？", "Leave this capture?", "このキャプチャを終了しますか？", "이 캡처를 종료할까요?",
  "Quitter cette capture ?", "Diese Aufnahme verlassen?", "¿Salir de esta captura?")
X(LEAVE_KEEP, "退出时提示", "結束時提示", "Ask when leaving", "終了時に確認する", "종료할 때 확인", "Demander en quittant",
  "Beim Verlassen fragen", "Preguntar al salir")
X(LEAVE_YES, "退出", "結束", "Leave", "終了", "종료", "Quitter", "Verlassen", "Salir")
X(H_CAPTURE, "截屏:", "截圖:", "Capture:", "キャプチャ:", "캡처:", "Capturer :", "Aufnehmen:", "Capturar:")
X(H_QUICK, "快速截屏:", "快速截圖:", "Quick capture:", "クイック撮影:", "빠른 캡처:", "Capture rapide :", "Schnellaufnahme:",
  "Captura rápida:")
X(H_PIN, "贴图:", "貼圖:", "Pin:", "ピン留め:", "고정:", "Épingler :", "Anheften:", "Fijar:")
X(H_TOGGLE,
  "隐藏/显示所有贴图:", "隱藏/顯示所有貼圖:", "Hide/show pins:", "ピン表示切替:", "고정 표시/숨김:",
  "Masquer/afficher :", "Pins ein/aus:", "Ocultar/mostrar:")
X(H_OCR, "识别文字:", "辨識文字:", "Read text:", "文字認識:", "텍스트 인식:", "Lire le texte :", "Text erkennen:", "Leer texto:")
X(H_OCRCOPY, "复制文字:", "複製文字:", "Copy text:", "文字コピー:", "텍스트 복사:", "Copier le texte :", "Text kopieren:",
  "Copiar texto:")
X(H_GLOBAL, "全局快捷键", "全域快速鍵", "Global shortcuts", "グローバルキー", "전역 단축키", "Raccourcis globaux", "Globale Tasten", "Atajos globales")
X(H_LOCAL, "仅限截图选区和当前贴图", "僅限截圖選區和目前貼圖", "Selection or focused pin only", "選択範囲・アクティブなピンのみ",
  "선택 영역 또는 활성 핀에서만", "Sélection ou épingle active", "Auswahl oder aktives Bild", "Selección o imagen activa")
X(H_GLOBAL_OCR, "框选并识别文字:", "框選並辨識文字:", "Select + read:", "選択して認識:", "선택 후 인식:", "Zone et lecture :", "Bereich lesen:", "Área y lectura:")
X(H_GLOBAL_COPY, "框选并复制文字:", "框選並複製文字:", "Select + copy text:", "選択して文字コピー:", "선택 후 복사:", "Zone et copie :", "Text kopieren:", "Área y copia:")
X(H_ALTERNATIVE, "Ctrl+Shift+C 已被占用，可将“复制文字”改为 Ctrl+Alt+C。", "Ctrl+Shift+C 已被占用，可將「複製文字」改為 Ctrl+Alt+C。",
  "Ctrl+Shift+C is in use. Try Ctrl+Alt+C for copying text.", "Ctrl+Shift+C は使用中です。Ctrl+Alt+C をお試しください。",
  "Ctrl+Shift+C 사용 중. Ctrl+Alt+C를 사용해 보세요.", "Ctrl+Shift+C indisponible. Essayez Ctrl+Alt+C.",
  "Ctrl+Shift+C belegt. Versuchen Sie Ctrl+Alt+C.", "Ctrl+Shift+C en uso. Prueba Ctrl+Alt+C.")
X(H_TAKEN, "%s 已被占用或系统保留，请换用其他组合。", "%s 已被占用或系統保留，請改用其他組合。",
  "%s is in use or reserved. Try another shortcut.", "%s は使用中です。別のキーを選んでください。",
  "%s 사용 중. 다른 키를 선택하세요.", "%s est réservé ou utilisé. Essayez un autre raccourci.",
  "%s ist belegt oder reserviert. Andere Tasten wählen.", "%s está en uso o reservado. Prueba otra combinación.")
X(H_GUIDE, "单击输入框后按组合键。Esc 取消，Backspace 清除。", "點選輸入框後按快速鍵。Esc 取消，Backspace 清除。",
  "Click a field and press the keys. Esc cancels, Backspace clears.", "キーを入力。Esc で取消、Backspace で解除。",
  "키를 누르세요. Esc 취소, Backspace 삭제.", "Appuyez sur les touches. Échap annule, retour arrière efface.",
  "Tasten drücken. Esc bricht ab, Rücktaste löscht.", "Pulsa las teclas. Esc cancela, Retroceso borra.")
X(H_MISSED, "未收到完整组合键，可能被其他程序拦截。请重试或按 Esc 取消。", "未收到完整快速鍵，可能被其他程式攔截。請重試或按 Esc 取消。",
  "Incomplete shortcut. Another app may use it. Retry or press Esc.", "キーを取得できません。再試行または Esc。",
  "단축키를 받지 못했습니다. 다시 시도하거나 Esc를 누르세요.", "Raccourci incomplet. Réessayez ou appuyez sur Échap.",
  "Unvollständig. Erneut versuchen oder Esc drücken.", "Atajo incompleto. Inténtalo de nuevo o pulsa Esc.")
X(H_CONFLICT, "该快捷键已占用或无法用于选区，请换一个组合。", "此快速鍵已使用或無法用於選區，請更換。",
  "Shortcut in use or unavailable for selections. Choose another.", "使用中または無効なキーです。", "사용 중이거나 지원하지 않는 단축키입니다.",
  "Raccourci utilisé ou indisponible.", "Tastenkürzel belegt oder nicht verfügbar.", "Atajo ocupado o no disponible.")
X(H_FULLSCREEN,
  "全屏程序（如游戏）在前台时让出快捷键", "全螢幕程式（如遊戲）在前景時讓出快速鍵", "Leave the hotkeys to full-screen apps (like games)",
  "全画面のアプリ（ゲームなど）にホットキーを譲る", "전체 화면 앱(게임 등)에 단축키 양보",
  "Laisser les raccourcis aux applis plein écran (jeux…)", "Vollbild-Apps (z. B. Spielen) die Tastenkürzel überlassen",
  "Ceder los atajos en pantalla completa (juegos, etc.)")
X(H_APPS,
  "让出快捷键的程序:", "讓出快速鍵的程式:", "Leave the hotkeys to:", "ホットキーを譲るアプリ:", "단축키를 양보할 앱:",
  "Laisser les raccourcis à :", "Tastenkürzel überlassen:", "Ceder los atajos a:")
X(H_APPS_BTN, "管理", "管理", "Manage", "管理", "관리", "Gérer", "Verwalten", "Gestionar")
/* the window that lists them, and the one that takes them as text */
X(APPS_TITLE,
  "让出快捷键的程序", "讓出快速鍵的程式", "Apps the hotkeys are left to", "ホットキーを譲るアプリ",
  "단축키를 양보할 앱", "Applis auxquelles laisser les raccourcis", "Apps, denen die Tastenkürzel überlassen werden",
  "Apps a las que ceder los atajos")
X(APPS_NEW, "新建(&N)", "新增(&N)", "&New", "新規(&N)", "새로 만들기(&N)", "&Nouveau", "&Neu", "&Nuevo")
X(APPS_EDIT, "编辑(&E)", "編輯(&E)", "&Edit", "編集(&E)", "편집(&E)", "&Modifier", "&Bearbeiten", "&Editar")
X(APPS_BROWSE, "浏览(&B)…", "瀏覽(&B)…", "&Browse…", "参照(&B)…", "찾아보기(&B)…", "Pa&rcourir…", "Durc&hsuchen…",
  "E&xaminar…")
X(APPS_DELETE, "删除(&D)", "刪除(&D)", "&Delete", "削除(&D)", "삭제(&D)", "&Supprimer", "&Löschen", "E&liminar")
X(APPS_TEXT, "编辑文本(&T)…", "編輯文字(&T)…", "Edit &text…", "テキストを編集(&T)…", "텍스트 편집(&T)…",
  "Modifier le &texte…", "&Text bearbeiten…", "Editar &texto…")
X(APPS_TEXT_LABEL,
  "程序的文件名，用 | 隔开:", "程式的檔案名稱，以 | 隔開:", "File names of the apps, with | between them:",
  "アプリのファイル名（| で区切る）:", "앱 파일 이름 (|로 구분):", "Noms de fichier des applis, séparés par | :",
  "Dateinamen der Apps, getrennt durch |:", "Nombres de archivo de las apps, separados por |:")
X(APPS_FILTER, "程序 (*.exe)", "程式 (*.exe)", "Programs (*.exe)", "プログラム (*.exe)", "프로그램 (*.exe)",
  "Programmes (*.exe)", "Programme (*.exe)", "Programas (*.exe)")
X(H_BUILTIN, "内置快捷键", "內建快速鍵", "Shortcuts", "ショートカット", "단축키 목록", "Aide-mémoire",
  "Tastenkürzel", "Ver atajos")
X(OK_BTN, "确定", "確定", "OK", "OK", "확인", "OK", "OK", "Aceptar")
X(U_VERSION,
  "当前版本：%s", "目前版本：%s", "Version %s", "現在のバージョン：%s", "현재 버전: %s", "Version %s",
  "Version %s", "Versión %s")
X(U_CHECK_BTN, "检查更新", "檢查更新", "Check now", "更新を確認", "지금 확인", "Rechercher", "Jetzt suchen",
  "Buscar")
X(U_INSTALL_BTN, "下载更新", "下載更新", "Download update", "今すぐ更新", "지금 업데이트", "Mettre à jour",
  "Aktualisieren", "Actualizar")
X(U_AUTO,
  "自动检查更新", "自動檢查更新", "Check for updates automatically", "自動で更新を確認", "업데이트 자동 확인",
  "Recherche automatique", "Automatisch nach Updates suchen", "Buscar automáticamente")
X(U_RELEASES, "前往下载", "前往下載", "View release", "配布ページ", "다운로드", "Télécharger", "Download", "Descargar")
X(U_PORTABLE,
  "便携版会检查 GitHub 正式版。有新版时，请下载 portable 文件，退出后替换原文件。",
  "可攜版會檢查 GitHub 正式版。請下載 portable 檔案，結束後替換原檔。",
  "Portable mode checks GitHub releases. Download the portable EXE and replace it after exiting.",
  "GitHub で更新を確認します。終了後にポータブル版の EXE を置き換えてください。",
  "GitHub에서 확인합니다. 종료한 후 휴대용 EXE를 교체하세요.",
  "Téléchargez la version portable sur GitHub. Quittez avant de remplacer le fichier EXE.",
  "Portable EXE von GitHub herunterladen und nach dem Beenden ersetzen.",
  "Descarga el EXE portátil de GitHub y reemplázalo después de salir.")
X(U_HINT,
  "自动检查仅提示新版本。下载后会校验 SHA-256，经你确认再安装并重启 snipz。",
  "下載後驗證 SHA-256，確認後才安裝並重新啟動 snipz。",
  "After SHA-256 verification, confirm to install and restart snipz.",
  "GitHub の正式版を確認します。更新時は SHA-256 を検証し、再起動します。",
  "GitHub에서 확인합니다. 업데이트 시 SHA-256을 검증하고 앱을 다시 시작합니다.",
  "Versions GitHub. La mise à jour vérifie SHA-256 et redémarre l’application.",
  "GitHub-Releases. Das Update prüft SHA-256 und startet die App neu.",
  "Versiones de GitHub. Al actualizar se verifica SHA-256 y se reinicia la aplicación.")
X(A_VERSION,
  "版本：%s", "版本：%s", "Version %s", "バージョン：%s", "버전: %s", "Version %s", "Version %s", "Versión %s")
X(A_RELEASE_DATE,
  "发布日期：%s", "發行日期：%s", "Released on %s", "リリース日：%s", "출시일: %s", "Date de sortie : %s",
  "Veröffentlicht am %s", "Fecha de publicación: %s")
X(A_LICENSE,
  "开源许可：MIT License", "開源授權：MIT License", "License: MIT", "ライセンス：MIT License",
  "라이선스: MIT", "Licence : MIT", "Lizenz: MIT", "Licencia: MIT")
X(HKF_PRESS, "按下快捷键", "按下快速鍵", "Press the keys", "キーを押してください", "단축키를 누르세요",
  "Tapez le raccourci", "Tasten drücken", "Pulsa las teclas")
/* the shortcut list: three groups, then what each row does and its keys */
X(SC_G_CAPTURE, "截图", "截圖", "Capture", "キャプチャ", "캡처", "Capture", "Aufnahme", "Captura")
X(SC_G_PIN, "贴图", "貼圖", "Pins", "ピン留め", "고정", "Épingles", "Pins", "Fijadas")
X(SC_G_TIPS, "小技巧", "小技巧", "Tips", "ヒント", "팁", "Astuces", "Tipps", "Trucos")
X(SC_START, "开始截图", "開始截圖", "Start a capture", "キャプチャ開始", "캡처 시작", "Lancer une capture",
  "Aufnahme starten", "Capturar")
X(SC_QUICK,
  "全屏截图并保存", "全螢幕截圖並儲存", "Save the whole screen", "全画面を保存", "전체 화면 저장",
  "Enregistrer tout l'écran", "Ganzen Bildschirm speichern", "Guardar toda la pantalla")
X(SC_WINDOW,
  "选中整个窗口", "選取整個視窗", "Select a whole window", "ウィンドウ全体を選択", "창 전체 선택",
  "Sélectionner une fenêtre", "Ganzes Fenster wählen", "Seleccionar una ventana")
X(SC_COPY, "复制", "複製", "Copy", "コピー", "복사", "Copier", "Kopieren", "Copiar")
X(SC_SAVE, "保存", "儲存", "Save", "保存", "저장", "Enregistrer", "Speichern", "Guardar")
X(SC_PIN, "贴到屏幕", "貼到螢幕", "Pin to the screen", "画面にピン留め", "화면에 고정", "Épingler à l'écran",
  "Anheften", "Fijar en pantalla")
X(SC_OCR, "识别文字", "辨識文字", "Recognize text", "文字を読み取る", "텍스트 인식", "Reconnaître le texte", "Text erkennen",
  "Reconocer texto")
X(SC_LONG, "长截图", "長截圖", "Scrolling capture", "スクロールキャプチャ", "스크롤 캡처", "Capture défilante", "Scrollaufnahme",
  "Captura con desplazamiento")
X(SC_CANCEL, "退出", "取消", "Cancel", "キャンセル", "취소", "Quitter", "Abbrechen", "Cancelar")
X(SC_UNDO, "撤销", "復原", "Undo", "元に戻す", "실행 취소", "Annuler", "Rückgängig", "Deshacer")
X(SC_PIN_CLIP,
  "把剪贴板贴出来", "把剪貼簿貼出來", "Pin the clipboard", "クリップボードをピン留め", "클립보드 내용 고정",
  "Épingler le presse-papiers", "Zwischenablage anheften", "Fijar el portapapeles")
X(SC_ZOOM, "放大缩小", "縮放", "Zoom", "拡大縮小", "확대/축소", "Zoom", "Zoomen", "Zoom")
X(SC_OPACITY, "调透明度", "調整透明度", "Opacity", "不透明度", "불투명도", "Opacité", "Deckkraft", "Opacidad")
X(SC_CLOSE, "关掉", "關閉", "Close", "閉じる", "닫기", "Fermer", "Schließen", "Cerrar")
X(SC_GROW,
  "选大一点 / 小一点", "選大一點 / 小一點", "Bigger / smaller area", "範囲を広く / 狭く", "영역 넓게 / 좁게",
  "Zone plus grande / petite", "Bereich größer / kleiner", "Zona mayor / menor")
X(SC_NUDGE, "挪一个像素", "移動一個像素", "Move by one pixel", "1 ピクセル移動", "1픽셀 이동",
  "Déplacer d'un pixel", "Um 1 Pixel verschieben", "Mover un píxel")
X(SC_NUDGE10, "挪十个像素", "移動十個像素", "Move by ten pixels", "10 ピクセル移動", "10픽셀 이동",
  "Déplacer de dix pixels", "Um 10 Pixel verschieben", "Mover diez píxeles")
X(SC_COLOR, "取颜色", "取色", "Pick a color", "色を取得", "색상 추출", "Prélever une couleur", "Farbe kopieren",
  "Copiar el color")
X(K_CLICK, "单击", "點一下", "Click", "クリック", "클릭", "Clic", "Klick", "Clic")
X(K_ENTER_DBL,
  "Enter 或 双击", "Enter 或 點兩下", "Enter or double-click", "Enter またはダブルクリック", "Enter 또는 더블클릭",
  "Enter ou double-clic", "Enter oder Doppelklick", "Enter o doble clic")
X(K_WHEEL, "滚轮", "滾輪", "Wheel", "ホイール", "휠", "Molette", "Mausrad", "Rueda")
X(K_CTRL_WHEEL, "Ctrl+滚轮", "Ctrl+滾輪", "Ctrl+Wheel", "Ctrl+ホイール", "Ctrl+휠", "Ctrl+Molette", "Ctrl+Mausrad",
  "Ctrl+Rueda")
X(K_DBL_ESC,
  "双击 或 Esc", "點兩下 或 Esc", "Double-click or Esc", "ダブルクリックまたは Esc", "더블클릭 또는 Esc",
  "Double-clic ou Esc", "Doppelklick oder Esc", "Doble clic o Esc")
X(K_WHEEL_CAP,
  "截图时滚轮", "截圖時滾輪", "Wheel while capturing", "キャプチャ中にホイール", "캡처 중 휠",
  "Molette pendant la capture", "Mausrad bei der Aufnahme", "Rueda al capturar")
X(K_ARROWS, "方向键、W A S D", "方向鍵、W A S D", "Arrow keys, W A S D", "矢印キー、W A S D", "방향키, W A S D",
  "Flèches, W A S D", "Pfeiltasten, W A S D", "Flechas, W A S D")
X(K_SHIFT_SAME, "同时按住 Shift", "同時按住 Shift", "The same with Shift", "Shift を押しながら", "Shift를 누른 채",
  "Les mêmes avec Shift", "Dieselben mit Shift", "Las mismas con Shift")
X(K_C_CAP,
  "截图时按 C", "截圖時按 C", "C while capturing", "キャプチャ中に C", "캡처 중 C", "C pendant la capture",
  "C bei der Aufnahme", "C al capturar")
X(SC_UNSET, "（未设置）", "（未設定）", "(none)", "（未設定）", "(없음)", "(aucun)", "(nicht belegt)",
  "(sin asignar)")
/* the update page's status line */
X(U_NOTES, "更新日志", "更新日誌", "Release notes", "更新履歴", "변경 사항", "Nouveautés", "Änderungen", "Novedades")
X(U_RETRY, "重新检查", "重新檢查", "Retry", "再試行", "다시 시도", "Réessayer", "Erneut prüfen", "Reintentar")
X(U_CHECKED_AT, "上次成功检查", "上次成功檢查", "Last checked", "最終確認", "마지막 확인", "Dernière vérification", "Zuletzt geprüft", "Última consulta")
X(U_PUBLIC, "当前构建高于公开版。公开版", "目前版本高於公開版。公開版", "Local build is newer. Public version", "公開版より新しいビルドです。公開版",
  "로컬 버전이 더 높습니다. 공개 버전", "Version locale plus récente. Version publique", "Lokaler Build neuer. Veröffentlicht", "Versión local más reciente. Pública")
X(U_NOT_READY, "更新包或校验文件暂不可用，请稍后重试。", "更新檔或校驗檔暫不可用，請稍後重試。",
  "Package or checksum unavailable. Retry later.", "ファイルを確認できません。後で再試行してください。", "파일 확인 실패. 나중에 다시 시도하세요.",
  "Fichiers indisponibles. Réessayez plus tard.", "Paket oder Prüfsumme nicht verfügbar.", "Paquete o suma no disponible.")
X(U_VERIFYING, "正在校验 SHA-256…", "正在驗證 SHA-256…", "Verifying SHA-256…", "SHA-256 を検証中…", "SHA-256 확인 중…",
  "Vérification SHA-256…", "Prüfe SHA-256…", "Verificando SHA-256…")
X(U_VERIFIED, "已下载，SHA-256 校验通过。", "已下載，SHA-256 驗證通過。", "Downloaded and SHA-256 verified.", "SHA-256 検証済み。",
  "SHA-256 확인 완료.", "SHA-256 vérifié.", "SHA-256 geprüft.", "SHA-256 verificado.")
X(U_RESTART, "现在安装并重启 snipz 吗？", "現在安裝並重新啟動 snipz 嗎？", "Install and restart snipz now?", "インストールして snipz を再起動しますか？",
  "설치 후 snipz를 다시 시작할까요?", "Installer et redémarrer snipz ?", "Jetzt installieren und snipz neu starten?", "¿Instalar y reiniciar snipz?")
X(U_CHECKING, "正在检查...", "正在檢查...", "Checking...", "確認中...", "확인 중...", "Recherche...",
  "Suche läuft...", "Buscando...")
X(U_CHECK_FAILED, "检查失败。", "檢查失敗。", "Check failed.", "確認に失敗しました。", "확인 실패.",
  "Échec de la recherche.", "Suche fehlgeschlagen.", "Error al buscar.")
X(U_NEWER,
  "有新版本：%s", "有新版本：%s", "New version: %s", "新バージョン：%s", "새 버전: %s",
  "Nouvelle version : %s", "Neue Version: %s", "Nueva versión: %s")
X(U_LATEST,
  "已是最新版本。", "已是最新版本。", "You're up to date.", "最新バージョンです。", "최신 버전입니다.",
  "Vous êtes à jour.", "Alles aktuell.", "Estás al día.")
X(U_NONE,
  "还没有发布的版本。", "還沒有發布的版本。", "No release yet.", "まだリリースがありません。",
  "아직 공개된 버전이 없습니다.", "Aucune version publiée.", "Noch keine Version veröffentlicht.",
  "Aún no hay versiones.")
X(U_NET_FAILED,
  "检查失败，请检查网络。", "檢查失敗，請確認網路。", "Check failed. Is the network up?",
  "確認に失敗。接続を確認してください。", "확인 실패. 네트워크를 확인하세요.", "Échec. Vérifiez le réseau.",
  "Fehlgeschlagen. Netzwerk prüfen.", "Error. Revisa la conexión.")
X(U_CONFIRM,
  "更新时 snipz 会重新启动，屏幕上的贴图会关掉。\n要继续吗？",
  "更新時 snipz 會重新啟動，螢幕上的貼圖會關掉。\n要繼續嗎？",
  "Updating restarts snipz and closes the pins on screen.\nContinue?",
  "更新すると snipz が再起動し、画面上のピンは閉じられます。\n続けますか？",
  "업데이트하면 snipz가 다시 시작되고 화면의 고정 이미지가 닫힙니다.\n계속할까요?",
  "La mise à jour relance snipz et ferme les épingles à l'écran.\nContinuer ?",
  "Das Update startet snipz neu und schließt die Pins auf dem Bildschirm.\nFortfahren?",
  "Al actualizar, snipz se reinicia y se cierran las imágenes fijadas.\n¿Continuar?")
X(U_DOWNLOADING, "正在下载...", "正在下載...", "Downloading...", "ダウンロード中...", "다운로드 중...",
  "Téléchargement...", "Download läuft...", "Descargando...")
X(U_DOWNLOAD_PCT,
  "正在下载... %d%%", "正在下載... %d%%", "Downloading... %d%%", "ダウンロード中... %d%%", "다운로드 중... %d%%",
  "Téléchargement... %d%%", "Download läuft... %d%%", "Descargando... %d%%")
X(U_DOWNLOAD_FAILED,
  "下载失败，请稍后再试。", "下載失敗，請稍後再試。", "Download failed. Try again later.",
  "ダウンロード失敗。後でお試しください。", "다운로드 실패. 나중에 다시 시도하세요.",
  "Échec. Réessayez plus tard.", "Fehlgeschlagen. Später erneut versuchen.", "Error. Inténtalo más tarde.")
X(U_INSTALLING, "正在安装...", "正在安裝...", "Installing...", "インストール中...", "설치 중...",
  "Installation...", "Installation läuft...", "Instalando...")
X(U_INSTALL_FAILED,
  "安装失败。", "安裝失敗。", "Install failed.", "インストールに失敗しました。", "설치 실패.",
  "Échec de l'installation.", "Installation fehlgeschlagen.", "Error al instalar.")
X(AUTOSTART_ADD_FAILED,
  "无法创建开机启动快捷方式。", "無法建立開機啟動捷徑。", "Cannot create the startup shortcut.",
  "スタートアップのショートカットを作成できません。", "시작 프로그램 바로 가기를 만들 수 없습니다.",
  "Impossible de créer le raccourci de démarrage.", "Die Autostart-Verknüpfung lässt sich nicht anlegen.",
  "No se puede crear el acceso directo de inicio.")
X(AUTOSTART_DEL_FAILED,
  "无法删除开机启动快捷方式。", "無法刪除開機啟動捷徑。", "Cannot remove the startup shortcut.",
  "スタートアップのショートカットを削除できません。", "시작 프로그램 바로 가기를 삭제할 수 없습니다.",
  "Impossible de supprimer le raccourci de démarrage.", "Die Autostart-Verknüpfung lässt sich nicht löschen.",
  "No se puede quitar el acceso directo de inicio.")

/* ---- uninstall (uninstall.c); the title is also the Start menu shortcut's name ---- */
X(UNINST_TITLE,
  "卸载 snipz", "解除安裝 snipz", "Uninstall snipz", "snipz のアンインストール", "snipz 제거",
  "Désinstaller snipz", "snipz deinstallieren", "Desinstalar snipz")
X(UNINST_CONFIRM,
  "要卸载 snipz 吗？\n程序、设置和快捷方式都会删除。", "要解除安裝 snipz 嗎？\n程式、設定和捷徑都會刪除。",
  "Uninstall snipz?\nThe program, its settings and shortcuts will be removed.",
  "snipz をアンインストールしますか？\nプログラム、設定、ショートカットが削除されます。",
  "snipz를 제거할까요?\n프로그램, 설정, 바로 가기가 모두 삭제됩니다.",
  "Désinstaller snipz ?\nLe programme, ses réglages et ses raccourcis seront supprimés.",
  "snipz deinstallieren?\nProgramm, Einstellungen und Verknüpfungen werden entfernt.",
  "¿Desinstalar snipz?\nSe eliminarán el programa, sus ajustes y sus accesos directos.")
X(UNINST_DONE,
  "snipz 已卸载。", "snipz 已解除安裝。", "snipz was uninstalled.",
  "snipz をアンインストールしました。", "snipz가 제거되었습니다.", "snipz a été désinstallé.",
  "snipz wurde deinstalliert.", "snipz se ha desinstalado.")

/* ---- the comments at the top of snipz.ini (config.c) ---- */
X(INI_1,
  "; snipz 设置（删除本文件即恢复默认）\r\n", "; snipz 設定（刪除本檔案即還原預設值）\r\n",
  "; snipz settings (delete this file to reset them)\r\n",
  "; snipz の設定（このファイルを削除すると既定に戻ります）\r\n",
  "; snipz 설정 (이 파일을 지우면 기본값으로 돌아갑니다)\r\n",
  "; Réglages de snipz (supprimez ce fichier pour les réinitialiser)\r\n",
  "; snipz-Einstellungen (Datei löschen setzt sie zurück)\r\n",
  "; Ajustes de snipz (borra este archivo para restablecerlos)\r\n")
X(INI_2,
  "; 热键写法：F1、Ctrl+Alt+A、Shift+PrtSc，none 表示不用\r\n",
  "; 快速鍵寫法：F1、Ctrl+Alt+A、Shift+PrtSc，none 表示不用\r\n",
  "; hotkeys: F1, Ctrl+Alt+A, Shift+PrtSc, or none\r\n",
  "; ホットキーの書き方：F1、Ctrl+Alt+A、Shift+PrtSc、使わないときは none\r\n",
  "; 단축키 형식: F1, Ctrl+Alt+A, Shift+PrtSc, 사용하지 않으면 none\r\n",
  "; raccourcis : F1, Ctrl+Alt+A, Shift+PrtSc, ou none\r\n",
  "; Tastenkürzel: F1, Ctrl+Alt+A, Shift+PrtSc oder none\r\n",
  "; atajos: F1, Ctrl+Alt+A, Shift+PrtSc, o none\r\n")
X(INI_3,
  "; capture：dxgi 最快，gdi 最省内存\r\n", "; capture：dxgi 最快，gdi 最省記憶體\r\n",
  "; capture: dxgi is the fastest, gdi uses the least memory\r\n", "; capture：dxgi は最速、gdi は省メモリ\r\n",
  "; capture: dxgi가 가장 빠르고 gdi가 메모리를 가장 적게 씁니다\r\n",
  "; capture : dxgi est le plus rapide, gdi le plus économe en mémoire\r\n",
  "; capture: dxgi ist am schnellsten, gdi braucht am wenigsten Speicher\r\n",
  "; capture: dxgi es el más rápido, gdi el que menos memoria usa\r\n")

/* ---- the capture overlay (ov_*.S) ---- */
/* tool bar tooltips: the tools in the order of the buttons */
X(PRIVACY_OPTIONS,
  "切换马赛克、模糊或智能擦除", "切換馬賽克、模糊或智慧擦除", "Mosaic, blur, or smart erase",
  "モザイク・ぼかし・スマート消去", "모자이크, 흐림, 스마트 지우기", "Mosaïque, flou ou effacement intelligent",
  "Verpixeln, Weichzeichnen oder intelligentes Entfernen", "Mosaico, desenfoque o borrado inteligente")
X(PRIVACY_MOSAIC, "马赛克", "馬賽克", "Mosaic", "モザイク", "모자이크", "Mosaïque", "Verpixeln", "Mosaico")
X(PRIVACY_BLUR, "模糊", "模糊", "Blur", "ぼかし", "흐림", "Flou", "Weichzeichnen", "Desenfoque")
X(PRIVACY_ERASE,
  "智能擦除", "智慧擦除", "Smart erase", "スマート消去", "스마트 지우기", "Effacement intelligent",
  "Intelligentes Entfernen", "Borrado inteligente")
X(TIP_TOOL1, "矩形  Ctrl+1", "矩形  Ctrl+1", "Rectangle  Ctrl+1", "四角形  Ctrl+1", "사각형  Ctrl+1",
  "Rectangle  Ctrl+1", "Rechteck  Ctrl+1", "Rectángulo  Ctrl+1")
X(TIP_TOOL2, "椭圆  Ctrl+2", "橢圓  Ctrl+2", "Ellipse  Ctrl+2", "楕円  Ctrl+2", "타원  Ctrl+2", "Ellipse  Ctrl+2",
  "Ellipse  Ctrl+2", "Elipse  Ctrl+2")
X(TIP_TOOL3, "直线  Ctrl+3", "直線  Ctrl+3", "Line  Ctrl+3", "直線  Ctrl+3", "직선  Ctrl+3", "Ligne  Ctrl+3",
  "Linie  Ctrl+3", "Línea  Ctrl+3")
X(TIP_TOOL4, "箭头样式  Ctrl+4", "箭頭樣式  Ctrl+4", "Arrow styles  Ctrl+4",
  "矢印スタイル  Ctrl+4", "화살표 스타일  Ctrl+4", "Styles de flèche  Ctrl+4",
  "Pfeilstile  Ctrl+4", "Estilos de flecha  Ctrl+4")
X(TIP_TOOL5, "画笔  Ctrl+5", "畫筆  Ctrl+5", "Pen  Ctrl+5", "ペン  Ctrl+5", "펜  Ctrl+5", "Crayon  Ctrl+5",
  "Stift  Ctrl+5", "Lápiz  Ctrl+5")
X(TIP_TOOL6, "记号笔  Ctrl+6", "螢光筆  Ctrl+6", "Marker  Ctrl+6", "マーカー  Ctrl+6", "형광펜  Ctrl+6",
  "Surligneur  Ctrl+6", "Textmarker  Ctrl+6", "Resaltador  Ctrl+6")
X(TIP_TOOL7, "马赛克、模糊、智能擦除  Ctrl+7", "馬賽克、模糊、智慧擦除  Ctrl+7", "Mosaic, blur and erase  Ctrl+7",
  "モザイク・ぼかし・消去  Ctrl+7", "모자이크, 흐림, 지우기  Ctrl+7", "Mosaïque, flou et gomme  Ctrl+7",
  "Verpixeln, Weichzeichnen und Löschen  Ctrl+7", "Mosaico, desenfoque y borrado  Ctrl+7")
X(TIP_TOOL8, "文字  Ctrl+8", "文字  Ctrl+8", "Text  Ctrl+8", "テキスト  Ctrl+8", "텍스트  Ctrl+8", "Texte  Ctrl+8",
  "Text  Ctrl+8", "Texto  Ctrl+8")
X(TIP_TOOL9, "序号  Ctrl+9", "序號  Ctrl+9", "Number  Ctrl+9", "番号  Ctrl+9", "번호  Ctrl+9", "Numéro  Ctrl+9",
  "Nummer  Ctrl+9", "Número  Ctrl+9")
X(TIP_TOOL10, "聚光灯 · 右键选样式", "聚光燈 · 右鍵選樣式", "Spotlight · Right-click for styles",
  "スポットライト · 右クリックでスタイル", "스포트라이트 · 우클릭으로 스타일 선택",
  "Projecteur · Clic droit pour les styles", "Spotlight · Rechtsklick für Stile", "Foco · Clic derecho para elegir estilo")
X(TIP_TOOL11, "放大镜", "放大鏡", "Magnifier", "拡大鏡", "돋보기", "Loupe", "Lupe", "Lupa")
X(TIP_UNDO, "撤销  Ctrl+Z", "復原  Ctrl+Z", "Undo  Ctrl+Z", "元に戻す  Ctrl+Z", "실행 취소  Ctrl+Z",
  "Annuler  Ctrl+Z", "Rückgängig  Ctrl+Z", "Deshacer  Ctrl+Z")
X(TIP_REDO, "重做  Ctrl+Y", "重做  Ctrl+Y", "Redo  Ctrl+Y", "やり直し  Ctrl+Y", "다시 실행  Ctrl+Y",
  "Rétablir  Ctrl+Y", "Wiederholen  Ctrl+Y", "Rehacer  Ctrl+Y")
X(TIP_PIN,
  "贴到屏幕  Ctrl+T / F3", "貼到螢幕  Ctrl+T / F3", "Pin to the screen  Ctrl+T / F3", "画面にピン留め  Ctrl+T / F3",
  "화면에 고정  Ctrl+T / F3", "Épingler à l'écran  Ctrl+T / F3", "Anheften  Ctrl+T / F3",
  "Fijar en pantalla  Ctrl+T / F3")
X(TIP_SAVE, "保存  Ctrl+S", "儲存  Ctrl+S", "Save  Ctrl+S", "保存  Ctrl+S", "저장  Ctrl+S", "Enregistrer  Ctrl+S",
  "Speichern  Ctrl+S", "Guardar  Ctrl+S")
X(TIP_QUIT, "退出  Esc", "取消  Esc", "Cancel  Esc", "キャンセル  Esc", "취소  Esc", "Quitter  Esc", "Abbrechen  Esc",
  "Cancelar  Esc")
X(TIP_COPY,
  "复制  Enter / Ctrl+C", "複製  Enter / Ctrl+C", "Copy  Enter / Ctrl+C", "コピー  Enter / Ctrl+C",
  "복사  Enter / Ctrl+C", "Copier  Enter / Ctrl+C", "Kopieren  Enter / Ctrl+C", "Copiar  Enter / Ctrl+C")
X(TIP_OCR,
  "识别文字", "辨識文字", "Recognize text", "文字を読み取る", "텍스트 인식",
  "Reconnaître le texte", "Text erkennen", "Reconocer texto")
X(TIP_OCRCOPY, "复制文字", "複製文字", "Copy text", "テキストをコピー",
  "텍스트 복사", "Copier le texte", "Text kopieren",
  "Copiar texto")
X(TIP_LONG, "长截图  Ctrl+L", "長截圖  Ctrl+L", "Scrolling capture  Ctrl+L", "スクロールキャプチャ  Ctrl+L", "스크롤 캡처  Ctrl+L",
  "Capture défilante  Ctrl+L", "Scrollaufnahme  Ctrl+L", "Captura con desplazamiento  Ctrl+L")
/* in the property bar, but two of the commands (B_FRONT and B_BACK follow B_LONG) */
X(TIP_FRONT, "置于顶层", "移到最上層", "Bring to front", "最前面へ移動", "맨 앞으로 가져오기", "Mettre au premier plan",
  "In den Vordergrund", "Traer al frente")
X(TIP_BACK, "置于底层", "移到最下層", "Send to back", "最背面へ移動", "맨 뒤로 보내기", "Mettre à l'arrière-plan",
  "In den Hintergrund", "Enviar al fondo")
/* the three sizes */
X(TIP_SIZE0, "细  (滚轮调节)", "細  (滾輪調整)", "Thin  (wheel to change)", "細い  (ホイールで調整)",
  "가늘게  (휠로 조절)", "Fin  (molette pour changer)", "Dünn  (Mausrad zum Ändern)", "Fino  (rueda para cambiar)")
X(TIP_SIZE1, "中  (滚轮调节)", "中  (滾輪調整)", "Medium  (wheel to change)", "普通  (ホイールで調整)",
  "보통  (휠로 조절)", "Moyen  (molette pour changer)", "Mittel  (Mausrad zum Ändern)",
  "Medio  (rueda para cambiar)")
X(TIP_SIZE2, "粗  (滚轮调节)", "粗  (滾輪調整)", "Thick  (wheel to change)", "太い  (ホイールで調整)",
  "굵게  (휠로 조절)", "Épais  (molette pour changer)", "Dick  (Mausrad zum Ändern)",
  "Grueso  (rueda para cambiar)")
/* the magnifier's three sizes: its factors, the same in every language */
X(TIP_ZOOM2, "×2", "×2", "×2", "×2", "×2", "×2", "×2", "×2")
X(TIP_ZOOM3, "×3", "×3", "×3", "×3", "×3", "×3", "×3", "×3")
X(TIP_ZOOM4, "×4", "×4", "×4", "×4", "×4", "×4", "×4", "×4")
/* the eight colors in the order of the swatches */
X(COLOR_RED, "红色", "紅色", "Red", "赤", "빨강", "Rouge", "Rot", "Rojo")
X(COLOR_ORANGE, "橙色", "橙色", "Orange", "オレンジ", "주황", "Orange", "Orange", "Naranja")
X(COLOR_YELLOW, "黄色", "黃色", "Yellow", "黄", "노랑", "Jaune", "Gelb", "Amarillo")
X(COLOR_GREEN, "绿色", "綠色", "Green", "緑", "초록", "Vert", "Grün", "Verde")
X(COLOR_BLUE, "蓝色", "藍色", "Blue", "青", "파랑", "Bleu", "Blau", "Azul")
X(COLOR_PURPLE, "紫色", "紫色", "Purple", "紫", "보라", "Violet", "Violett", "Morado")
X(COLOR_BLACK, "黑色", "黑色", "Black", "黒", "검정", "Noir", "Schwarz", "Negro")
X(COLOR_WHITE, "白色", "白色", "White", "白", "흰색", "Blanc", "Weiß", "Blanco")
X(OV_COPY_FAILED,
  "复制失败，截图已保留。请重试或另存为文件。", "複製失敗，截圖已保留。請重試或另存為檔案。",
  "Copy failed. Your capture is still open. Try again or save it to a file.",
  "コピーできません。再試行するか、ファイルに保存してください。", "복사 실패. 다시 시도하거나 파일로 저장하세요.",
  "Échec de la copie. Réessayez ou enregistrez la capture.", "Kopieren fehlgeschlagen. Erneut versuchen oder speichern.",
  "Error al copiar. Inténtalo de nuevo o guarda la captura.")
X(OV_RENDER_FAILED,
  "无法生成图像，已保留当前编辑。请缩小选区后重试。", "無法產生影像，請縮小選取範圍後重試。",
  "Could not create the image. Try a smaller selection.", "画像を作成できません。範囲を小さくしてください。",
  "이미지를 만들 수 없습니다. 영역을 줄여 보세요.", "Image impossible à créer. Réduisez la sélection.",
  "Bild konnte nicht erstellt werden. Auswahl verkleinern.", "No se pudo crear la imagen. Reduce la selección.")
X(LONG_SMALL,
  "长截图选区的宽和高至少需要 32 像素。", "長截圖範圍的寬和高至少需要 32 像素。",
  "Select at least 32 × 32 pixels for scrolling capture.", "32 × 32 ピクセル以上を選択してください。",
  "32 × 32 픽셀 이상을 선택하세요.", "Sélectionnez au moins 32 × 32 pixels.",
  "Mindestens 32 × 32 Pixel auswählen.", "Selecciona al menos 32 × 32 píxeles.")
X(LONG_DISCARD,
  "长截图会重新抓取屏幕，清除当前标注和遮盖，原文会重新出现。继续吗？",
  "長截圖會重新擷取螢幕，清除目前的標註與遮蓋，原文會重新出現。繼續嗎？",
  "Scrolling capture discards your annotations and reveals hidden content. Continue?",
  "スクロール撮影では注釈が消え、隠した内容が表示されます。続けますか？",
  "스크롤 캡처 시 주석이 사라지고 가린 내용이 다시 보입니다. 계속할까요?",
  "La capture défilante supprime les annotations et révèle le contenu masqué. Continuer ?",
  "Die Scrollaufnahme verwirft Markierungen und zeigt verdeckte Inhalte. Fortfahren?",
  "La captura con desplazamiento elimina las anotaciones y revela el contenido oculto. ¿Continuar?")
X(OV_SAVE_FAILED,
  "保存失败，请检查路径和权限。", "儲存失敗，請檢查路徑和權限。", "Save failed. Check the path and permissions.",
  "保存に失敗しました。パスと権限を確認してください。", "저장 실패. 경로와 권한을 확인하세요.",
  "Échec de l'enregistrement. Vérifiez le chemin et les droits.",
  "Speichern fehlgeschlagen. Pfad und Rechte prüfen.", "Error al guardar. Revisa la ruta y los permisos.")

/* ---- pins (pin.c) ---- */
X(PIN_OPACITY, "不透明度 %d%%", "不透明度 %d%%", "Opacity %d%%", "不透明度 %d%%", "불투명도 %d%%", "Opacité %d%%",
  "Deckkraft %d%%", "Opacidad %d%%")
X(PIN_COPIED, "已复制", "已複製", "Copied", "コピーしました", "복사됨", "Copié", "Kopiert", "Copiado")
X(PIN_SAVED, "已保存", "已儲存", "Saved", "保存しました", "저장됨", "Enregistré", "Gespeichert", "Guardado")
X(PIN_SAVE_FAILED, "保存失败", "儲存失敗", "Save failed", "保存できません", "저장 실패", "Échec", "Fehlgeschlagen",
  "Error al guardar")
X(PM_COPY, "复制\tCtrl+C", "複製\tCtrl+C", "Copy\tCtrl+C", "コピー\tCtrl+C", "복사\tCtrl+C", "Copier\tCtrl+C",
  "Kopieren\tCtrl+C", "Copiar\tCtrl+C")
X(PM_SAVE,
  "另存为...\tCtrl+S", "另存新檔...\tCtrl+S", "Save as...\tCtrl+S", "名前を付けて保存...\tCtrl+S",
  "다른 이름으로 저장...\tCtrl+S", "Enregistrer sous...\tCtrl+S", "Speichern unter...\tCtrl+S",
  "Guardar como...\tCtrl+S")
X(PM_RESET, "恢复原始大小", "原始大小", "Original size", "元のサイズに戻す", "원래 크기로", "Taille d'origine",
  "Originalgröße", "Tamaño original")
X(PM_CLOSE, "关闭\tEsc", "關閉\tEsc", "Close\tEsc", "閉じる\tEsc", "닫기\tEsc", "Fermer\tEsc", "Schließen\tEsc",
  "Cerrar\tEsc")
X(PM_OCR, "复制文字", "複製文字", "Copy text", "テキストをコピー", "텍스트 복사", "Copier le texte", "Text kopieren",
  "Copiar texto")
X(PM_TOP_ALL, "置顶所有贴图", "置頂所有貼圖", "All pins on top", "すべてのピンを手前に表示", "모든 고정 이미지를 위에",
  "Toutes les épingles au premier plan", "Alle Pins im Vordergrund", "Todas las imágenes siempre visibles")
X(PM_TOP, "置顶这个贴图", "置頂這張貼圖", "This pin on top", "このピンを手前に表示", "이 고정 이미지를 위에",
  "Cette épingle au premier plan", "Diesen Pin im Vordergrund", "Esta imagen siempre visible")

/* ---- text recognition (ocr.c) ---- */
X(OCR_WORKING, "正在识别...", "正在辨識...", "Reading the text...", "読み取り中...", "인식 중...",
  "Lecture du texte...", "Text wird erkannt...", "Leyendo el texto...")
X(OCR_COPIED, "文字已复制", "文字已複製", "Text copied", "テキストをコピーしました", "텍스트 복사됨", "Texte copié",
  "Text kopiert", "Texto copiado")
X(QUICK_SAVED, "截图已保存", "截圖已儲存", "Screenshot saved", "スクリーンショットを保存しました", "스크린샷 저장됨",
  "Capture enregistrée", "Screenshot gespeichert", "Captura guardada")
X(OCR_NONE, "没有识别到文字", "沒有辨識到文字", "No text found", "文字が見つかりません", "텍스트를 찾지 못했습니다",
  "Aucun texte trouvé", "Kein Text gefunden", "No se encontró texto")
X(OCR_MISSING,
  "还没有安装文字识别模块", "尚未安裝文字辨識模組", "The text recognition module is not installed",
  "文字認識モジュールがインストールされていません", "텍스트 인식 모듈이 설치되지 않았습니다",
  "Le module de reconnaissance de texte n'est pas installé", "Das Texterkennungsmodul ist nicht installiert",
  "El módulo de reconocimiento de texto no está instalado")
X(OCR_FAILED, "识别失败", "辨識失敗", "Text recognition failed", "文字認識に失敗しました", "텍스트 인식 실패",
  "Échec de la reconnaissance", "Texterkennung fehlgeschlagen", "Error al reconocer el texto")
X(OCR_COPY, "复制", "複製", "Copy", "コピー", "복사", "Copier", "Kopieren", "Copiar")
X(OCR_TABLE, "表格", "表格", "Table", "表", "표", "Tableau", "Tabelle", "Tabla")

/* ---- the long screenshot (scroll.c) ---- */
X(LONG_HINT, "滚动页面，自动拼接", "捲動頁面，自動拼接", "Scroll the page: it is stitched as you go", "ページをスクロールすると自動でつなぎます",
  "페이지를 스크롤하면 자동으로 이어 붙입니다", "Faites défiler la page : elle est assemblée au fur et à mesure",
  "Seite scrollen: sie wird laufend zusammengesetzt", "Desplaza la página: se va uniendo sola")
X(LONG_LOST, "滚得太快了，往回滚一点", "捲得太快了，往回捲一點", "Too fast: scroll back a little", "速すぎます。少し戻してください", "너무 빠릅니다. 조금 되돌려 주세요",
  "Trop vite : revenez un peu en arrière", "Zu schnell: ein Stück zurückscrollen",
  "Demasiado rápido: vuelve un poco atrás")
X(LONG_FULL, "已经到最大长度", "已達最大長度", "As long as it can get", "これ以上は長くできません", "최대 길이에 도달했습니다",
  "Longueur maximale atteinte", "Maximale Länge erreicht", "Longitud máxima alcanzada")

/* ---- preferences: the text recognition page (settings.c, ocr_get.c) ---- */
X(O_INCOMPLETE, "缺少 OCR 运行库，现有模型暂不可用", "缺少 OCR 執行階段，模型暫不可用", "OCR runtime missing. Models unavailable.",
  "OCR ランタイムがありません", "OCR 런타임 없음", "Moteur OCR manquant", "OCR-Laufzeit fehlt", "Falta el motor OCR")
X(O_GET_HELP, "保存截图后，前往「首选项 → 文字识别」下载安装。", "儲存截圖後，前往「偏好設定 → 文字辨識」安裝。",
  "Save your capture, then install OCR in Preferences → Text recognition.", "保存後、設定の文字認識からインストールしてください。",
  "캡처를 저장하고 설정에서 OCR을 설치하세요.", "Enregistrez la capture puis installez le module OCR dans les préférences.",
  "Aufnahme speichern, dann OCR in den Einstellungen installieren.", "Guarda la captura e instala OCR en Preferencias.")
X(O_PORTABLE_HELP, "请在程序旁放置完整的 ocr 文件夹，或使用安装版。", "請在程式旁放置完整的 ocr 資料夾，或使用安裝版。",
  "Place the complete ocr folder beside snipz.exe or use the installer.", "ocr フォルダーを配置するか、インストーラーを使用してください。",
  "ocr 폴더를 추가하거나 설치 버전을 사용하세요.", "Ajoutez le dossier ocr complet ou installez snipz.",
  "Vollständigen ocr-Ordner hinzufügen oder snipz installieren.", "Añade la carpeta ocr completa o instala snipz.")
X(O_STATE_NONE, "文字识别模块：未安装", "文字辨識模組：未安裝", "Text recognition module: not installed", "文字認識モジュール: 未インストール",
  "텍스트 인식 모듈: 설치되지 않음", "Module de reconnaissance de texte : non installé", "Texterkennungsmodul: nicht installiert",
  "Módulo de reconocimiento de texto: no instalado")
X(O_STATE_OK, "已安装（模型文件 %d MB）", "已安裝（模型檔案 %d MB）", "Installed (model files: %d MB)",
  "インストール済み (モデルファイル: %d MB)", "설치됨 (모델 파일: %d MB)", "Installé (fichiers du modèle : %d Mo)",
  "Installiert (Modelldateien: %d MB)", "Instalado (archivos del modelo: %d MB)")
X(O_INSTALL_BTN, "下载并安装", "下載並安裝", "Download and install", "ダウンロードして導入", "다운로드 및 설치", "Télécharger et installer",
  "Laden und installieren", "Descargar e instalar")
X(O_CANCEL_BTN, "取消", "取消", "Cancel", "キャンセル", "취소", "Annuler", "Abbrechen", "Cancelar")
X(O_REMOVE_BTN, "删除模块", "移除模組", "Remove", "削除", "제거", "Supprimer", "Entfernen", "Quitar")
X(O_CHECK_FAILED, "下载的文件校验没有通过，请再试一次。", "下載的檔案驗證失敗，請再試一次。", "The download did not pass verification. Try again.",
  "ダウンロードしたファイルを検証できませんでした。もう一度お試しください。", "다운로드한 파일을 확인하지 못했습니다. 다시 시도하세요.",
  "Le fichier téléchargé n'a pas pu être vérifié. Réessayez.",
  "Der Download hat die Prüfung nicht bestanden. Bitte erneut versuchen.",
  "La descarga no superó la verificación. Inténtalo de nuevo.")
X(O_WRITE_FAILED, "无法写入程序所在的文件夹。", "無法寫入程式所在的資料夾。", "Cannot write to the program's folder.", "プログラムのフォルダーに書き込めません。",
  "프로그램 폴더에 쓸 수 없습니다.", "Impossible d'écrire dans le dossier du programme.",
  "In den Programmordner kann nicht geschrieben werden.", "No se puede escribir en la carpeta del programa.")
X(O_HINT,
  "选择识别档位。已安装的档位可以直接切换，其余档位需要先下载安装。下拉列表中的大小是模型文件大小，运行库共用。识别截图文字和表格时全程在本机运行。",
  "選擇辨識等級。已安裝的等級可直接切換，其餘等級需先下載安裝。下拉清單顯示模型檔案大小，執行庫共用。辨識截圖文字與表格全程在本機執行。",
  "Choose an OCR model. Installed models can be selected immediately. Install the others first. Sizes in the list are model files. All models share the runtime and recognize text and tables locally.",
  "OCR モデルを選択します。未インストールのモデルは先にインストールしてください。表示サイズはモデルのみで、ランタイムは共通です。文字と表はローカルで認識します。",
  "OCR 모델을 선택하세요. 설치된 모델은 즉시 전환할 수 있습니다. 표시 크기는 모델 파일 기준이며 런타임은 공유합니다. 텍스트와 표는 로컬에서 인식합니다.",
  "Choisissez un modèle OCR. Installez d’abord les modèles manquants. Les tailles indiquent la taille des fichiers du modèle. Le moteur est partagé et la reconnaissance est locale.",
  "OCR-Modell auswählen. Fehlende Modelle zuerst installieren. Die Größe gilt für die Modelldateien. Alle Modelle teilen sich die Laufzeit und erkennen Text und Tabellen lokal.",
  "Elige un modelo OCR. Instala primero los modelos que falten. El tamaño corresponde a los archivos del modelo. El motor es compartido y el reconocimiento es local.")

/* ---- the save dialog (image.S); | stands for the separator between filter parts ---- */
X(SAVE_FILTER,
  "PNG 图片 (*.png)|*.png|JPEG 图片 (*.jpg)|*.jpg;*.jpeg|BMP 图片 (*.bmp)|*.bmp|",
  "PNG 圖片 (*.png)|*.png|JPEG 圖片 (*.jpg)|*.jpg;*.jpeg|BMP 圖片 (*.bmp)|*.bmp|",
  "PNG image (*.png)|*.png|JPEG image (*.jpg)|*.jpg;*.jpeg|BMP image (*.bmp)|*.bmp|",
  "PNG 画像 (*.png)|*.png|JPEG 画像 (*.jpg)|*.jpg;*.jpeg|BMP 画像 (*.bmp)|*.bmp|",
  "PNG 이미지 (*.png)|*.png|JPEG 이미지 (*.jpg)|*.jpg;*.jpeg|BMP 이미지 (*.bmp)|*.bmp|",
  "Image PNG (*.png)|*.png|Image JPEG (*.jpg)|*.jpg;*.jpeg|Image BMP (*.bmp)|*.bmp|",
  "PNG-Bild (*.png)|*.png|JPEG-Bild (*.jpg)|*.jpg;*.jpeg|BMP-Bild (*.bmp)|*.bmp|",
  "Imagen PNG (*.png)|*.png|Imagen JPEG (*.jpg)|*.jpg;*.jpeg|Imagen BMP (*.bmp)|*.bmp|")
X(SAVE_TITLE, "保存截图", "儲存截圖", "Save the capture", "キャプチャを保存", "캡처 저장",
  "Enregistrer la capture", "Aufnahme speichern", "Guardar captura")
X(ARROW_SOLID, "实心箭头", "實心箭頭", "Solid arrow", "塗りつぶし矢印", "채운 화살표",
  "Flèche pleine", "Gefüllter Pfeil", "Flecha rellena")
X(ARROW_OPEN, "细线箭头", "細線箭頭", "Open arrow", "細線矢印", "가는 화살표",
  "Flèche ouverte", "Offener Pfeil", "Flecha abierta")
X(ARROW_WEDGE, "宽头箭头", "寬頭箭頭", "Wide arrow", "幅広矢印", "넓은 화살표",
  "Flèche large", "Breiter Pfeil", "Flecha ancha")
X(ARROW_DOUBLE, "双向箭头", "雙向箭頭", "Double-headed arrow", "両矢印", "양방향 화살표",
  "Flèche à deux pointes", "Doppelpfeil", "Flecha de doble punta")
X(SPOT_RECTANGLE, "矩形区域", "矩形區域", "Rectangular area", "矩形の範囲", "사각형 영역",
  "Zone rectangulaire", "Rechteckiger Bereich", "Área rectangular")
X(SPOT_ELLIPTICAL, "椭圆区域", "橢圓區域", "Elliptical area", "楕円の範囲", "타원형 영역",
  "Zone elliptique", "Elliptischer Bereich", "Área elíptica")
X(SPOT_DIM_LIGHT, "浅色遮罩（30%）", "淺色遮罩（30%）", "Light dimming (30%)", "明るいマスク（30%）", "약한 어둡기 (30%)",
  "Masque léger (30 %)", "Leichte Abdunklung (30 %)", "Máscara clara (30 %)")
X(SPOT_DIM_MEDIUM, "中等遮罩（50%）", "中等遮罩（50%）", "Medium dimming (50%)", "中間のマスク（50%）", "중간 어둡기 (50%)",
  "Masque moyen (50 %)", "Mittlere Abdunklung (50 %)", "Máscara media (50 %)")
X(SPOT_DIM_DARK, "深色遮罩（70%）", "深色遮罩（70%）", "Strong dimming (70%)", "暗いマスク（70%）", "강한 어둡기 (70%)",
  "Masque foncé (70 %)", "Starke Abdunklung (70 %)", "Máscara oscura (70 %)")
X(SPOT_OUTLINE_LABEL, "描边", "描邊", "Outline", "輪郭線", "테두리",
  "Contour", "Kontur", "Contorno")
X(BAR_MORE, "更多截图工具", "更多截圖工具", "More capture tools", "その他のツール", "추가 도구",
  "Autres outils", "Weitere Werkzeuge", "Más herramientas")
X(GEOMETRY_TOOLS, "几何图形 · 展开可选聚光灯", "幾何圖形 · 展開可選聚光燈", "Geometry tools · Expand for Spotlight",
  "図形ツール · 展開してスポットライト", "도형 도구 · 펼쳐서 스포트라이트 선택",
  "Outils de forme · Développer pour Projecteur", "Formwerkzeuge · Menü für Spotlight öffnen",
  "Herramientas de formas · Amplía para Foco")
X(GEOMETRY_SPOT, "聚光灯", "聚光燈", "Spotlight", "スポットライト", "스포트라이트",
  "Projecteur", "Spotlight", "Foco")
X(SPOT_OPTIONS, "聚光灯样式", "聚光燈樣式", "Spotlight options", "スポットライトの設定", "스포트라이트 옵션",
  "Options du projecteur", "Spotlight-Optionen", "Opciones de foco")
X(C_DISABLE_WHEEL, "禁用滚轮调整标注粗细和字号", "停用滾輪調整標註粗細和字級", "Disable wheel resizing for annotations",
  "ホイールで注釈のサイズを変更しない", "휠로 주석 크기 조절 안 함", "Désactiver la molette pour les annotations",
  "Mausrad für Anmerkungen deaktivieren", "Desactivar rueda para anotaciones")
X(C_REMEMBER_TOOLBAR, "记住工具栏的形状和遮盖模式", "記住工具列的工具選擇", "Remember toolbar tool choices",
  "ツールバーのツール選択を記憶", "도구 모음의 도구 선택 기억", "Mémoriser les outils de la barre",
  "Werkzeugauswahl in der Leiste merken", "Recordar las herramientas de la barra")
X(C_REMEMBER_TOOL, "选区完成后自动启用上次的标注工具", "截圖標註記住上次使用的工具", "Select the last annotation tool after capture",
  "キャプチャ時に前回の注釈ツールを選択", "캡처 후 마지막 주석 도구 선택", "Sélectionner le dernier outil d’annotation",
  "Letztes Anmerkungswerkzeug nach Aufnahme wählen", "Seleccionar la última herramienta de anotación")

#endif

#ifndef SETUP
X(U_DISABLED, "本地定制版已关闭官方更新检查。", "本機自訂版已關閉官方更新檢查。",
  "Official update checks are disabled in this local edition.", "このローカル版では公式更新の確認は無効です。",
  "이 로컬 버전은 공식 업데이트 확인을 사용하지 않습니다.", "Les mises à jour officielles sont désactivées pour cette édition.",
  "Die Suche nach offiziellen Updates ist in dieser lokalen Version deaktiviert.",
  "La búsqueda de actualizaciones oficiales está desactivada en esta edición local.")
#endif
