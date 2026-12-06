import type { AppLanguage, AppTheme, ResolvedLanguage, ResolvedTheme } from '../types/comfy';

export function resolveTheme(pref: AppTheme): ResolvedTheme {
  if (pref === 'dark' || pref === 'light') return pref;
  if (typeof window !== 'undefined' && typeof window.matchMedia === 'function') {
    return window.matchMedia('(prefers-color-scheme: dark)').matches ? 'dark' : 'light';
  }
  return 'dark';
}

export function resolveLanguage(pref: AppLanguage): ResolvedLanguage {
  if (pref === 'ru' || pref === 'en') return pref;
  if (typeof navigator !== 'undefined') {
    const lang = (navigator.language || '').toLowerCase();
    return lang.startsWith('ru') ? 'ru' : 'en';
  }
  return 'ru';
}

export interface Strings {
  nav: {
    unused: string;
    used: string;
    folders: string;
    cpp: string;
    ariaLabel: string;
    pickFolder: string;
    settings: string;
  };
  pathBar: {
    label: string;
    placeholder: string;
    clearPath: string;
    openWorkflowsLabel: string;
    openWorkflowsTooltip: string;
    openModelsLabel: string;
    openModelsTooltip: string;
    browse: string;
    scan: string;
    scanning: string;
  };
  emptyState: {
    title: string;
    descBefore: string;
    descMiddle: string;
    descAfter: string;
    pickBtn: string;
    sampleBtn: string;
    sampleLoadedToast: string;
  };
  overview: {
    ariaLabel: string;
    workflows: string;
    totalModels: string;
    usedModels: string;
    unusedModels: string;
  };
  folders: {
    empty: string;
    title: string;
    total: string;
    usedShort: string;
    unusedShort: string;
    occupied: string;
    reclaimable: string;
    cleanAction: (n: number) => string;
    usedAction: (n: number) => string;
  };
  table: {
    searchPlaceholder: string;
    folderFilterAria: string;
    allFolders: (n: number) => string;
    groupByFolder: (on: boolean) => string;
    cacheToggle: (hidden: boolean, n: number) => string;
    selectAllTitle: string;
    colFolder: string;
    colModel: string;
    colWorkflows: string;
    colType: string;
    colDetails: string;
    colSize: string;
    emptyUnusedAllUsed: string;
    emptyUsedNone: string;
    emptyFiltered: string;
    selectFolderAria: (folder: string) => string;
    selectModelAria: (name: string) => string;
    selectedCountInFolder: (n: number) => string;
    cacheHint: string;
    workflowsCount: (n: number) => string;
    detailsBtn: string;
    revealBtn: string;
    revealTitle: string;
    selectAll: (n: number) => string;
    unselectAll: string;
    selectCache: (n: number) => string;
    selectedSummary: string;
    moveToTrash: string;
    deletePermanent: string;
  };
  drawer: {
    ariaLabel: (name: string) => string;
    closeAria: string;
    fileSize: string;
    bytesUnit: string;
    comfyStatus: string;
    statusUsed: string;
    statusUnused: string;
    usedInCount: (n: number) => string;
    notFoundInCount: (n: number) => string;
    pathInModels: string;
    revealInFolder: string;
    techHeader: string;
    metaTitle: string;
    metaArch: string;
    metaBase: string;
    metaPrecision: string;
    metaTensors: string;
    workflowsHeader: string;
    matchReasonLabel: string;
    reasonRelPath: string;
    reasonRepoFolder: string;
    reasonFilename: string;
    noWorkflowsText: (n: number) => string;
    searchHeader: string;
    searchPlaceholder: string;
    searchBtn: string;
    searchingText: string;
    noExactRepo: (q: string) => string;
    civitMatches: string;
    searchHf: string;
    searchMirror: string;
    searchCivit: string;
    mirrorLabel: string;
    customFormTitle: string;
    savedBadge: string;
    customHfPlaceholder: string;
    customMirrorPlaceholder: string;
    customNotePlaceholder: string;
    openLink: string;
    openMirror: string;
    saveBtn: string;
  };
  deleteModal: {
    ariaTrash: string;
    ariaPermanent: string;
    titleTrash: string;
    titlePermanent: string;
    closeAria: string;
    selectedFiles: string;
    countUnit: string;
    freedSpace: string;
    moreFiles: (n: number) => string;
    usedWarning: (n: number) => string;
    fsAccessNote: string;
    trashNote: string;
    permanentWarning: string;
    sampleModeNote: string;
    readonlyModeNote: string;
    psTrash: string;
    psPerm: string;
    shTrash: string;
    shPerm: string;
    cancel: string;
    processing: string;
    confirmTrash: string;
    confirmPermanent: string;
    dismissFromList: string;
  };
  settings: {
    windowTitle: string;
    heading: string;
    subtitle: string;
    themeLabel: string;
    themeAuto: string;
    themeDark: string;
    themeLight: string;
    langLabel: string;
    langAuto: string;
    langRu: string;
    langEn: string;
    done: string;
  };
  cpp: {
    title: string;
    desc: string;
    copyCode: string;
    copied: string;
    loading: string;
  };
  messages: {
    noModelsDir: string;
    enterPathPrompt: string;
    scanError: string;
    serverUnreachable: string;
    dropFolderError: string;
    movedToTrashToast: (count: number, size: string) => string;
    deletedPermToast: (count: number, size: string) => string;
    deletedFilesToast: (count: number, size: string) => string;
    dismissedToast: (count: number) => string;
    revealBrowserFallback: (relPath: string) => string;
    revealFailed: string;
    revealOpened: (name: string) => string;
    folderOpened: (label: string) => string;
    folderOpenFailed: string;
    folderOpenBrowserFallback: (sub: string) => string;
  };
}

const RU: Strings = {
  nav: {
    unused: 'Неиспользуемые',
    used: 'Используемые',
    folders: 'По папкам',
    cpp: 'C++ / CMake',
    ariaLabel: 'Разделы анализатора',
    pickFolder: 'Выбрать папку',
    settings: 'Настройки',
  },
  pathBar: {
    label: 'Путь к корневой папке ComfyUI',
    placeholder: 'Например: C:\\COMFY\\Comfy (1)\\ComfyUI или выберите папку вручную',
    clearPath: 'Очистить путь',
    openWorkflowsLabel: 'Папка Workflow',
    openWorkflowsTooltip: 'Открыть папку с Workflow',
    openModelsLabel: 'Папка моделей',
    openModelsTooltip: 'Открыть папку с моделями',
    browse: 'Обзор...',
    scan: 'Сканировать',
    scanning: 'Сканирование...',
  },
  emptyState: {
    title: 'Анализ моделей и воркфлоу ComfyUI',
    descBefore:
      'Выберите корневую папку ComfyUI через «Обзор...», перетащите её сюда или укажите локальный путь и нажмите «Сканировать». Программа проверит папки ',
    descMiddle: ' и ',
    descAfter: ', сопоставит файлы с JSON-воркфлоу и сгруппирует модели по каталогам.',
    pickBtn: 'Выбрать папку ComfyUI',
    sampleBtn: 'Открыть пример структуры ComfyUI',
    sampleLoadedToast: 'Загружен пример структуры ComfyUI для ознакомления',
  },
  overview: {
    ariaLabel: 'Сводка сканирования',
    workflows: 'JSON воркфлоу',
    totalModels: 'Моделей всего',
    usedModels: 'Используются',
    unusedModels: 'Не используются',
  },
  folders: {
    empty: 'Нет данных по папкам моделей. Выполните сканирование ComfyUI.',
    title: 'Распределение объёма по подпапкам models',
    total: 'Всего',
    usedShort: 'Исп',
    unusedShort: 'Неисп',
    occupied: 'Занято всего',
    reclaimable: 'Можно освободить',
    cleanAction: (n) => `Очистить (${n})`,
    usedAction: (n) => `Используемые (${n})`,
  },
  table: {
    searchPlaceholder: 'Поиск модели, папки или архитектуры...',
    folderFilterAria: 'Фильтр по папке',
    allFolders: (n) => `Все папки (${n})`,
    groupByFolder: (on) => `По папкам: ${on ? 'ВКЛ' : 'ВЫКЛ'}`,
    cacheToggle: (hidden, n) => (hidden ? `Кэш: скрыт (${n})` : `Кэш: показан (${n})`),
    selectAllTitle: 'Выбрать или снять все видимые',
    colFolder: 'Папка',
    colModel: 'Модель',
    colWorkflows: 'Воркфлоу',
    colType: 'Тип',
    colDetails: 'Действия',
    colSize: 'Размер',
    emptyUnusedAllUsed: 'Отлично: все модели в папке models используются вашими воркфлоу.',
    emptyUsedNone: 'В просканированных воркфлоу пока не найдено совпадений с моделями.',
    emptyFiltered: 'По текущим фильтрам модели не найдены.',
    selectFolderAria: (f) => `Выбрать всю папку ${f}`,
    selectModelAria: (n) => `Выбрать ${n}`,
    selectedCountInFolder: (n) => `· выбрано ${n}`,
    cacheHint: 'служебный кэш HF',
    workflowsCount: (n) => `${n} воркфлоу`,
    detailsBtn: 'Подробнее',
    revealBtn: 'Открыть в папке',
    revealTitle: 'Открыть папку и выделить этот файл',
    selectAll: (n) => `Выбрать все (${n})`,
    unselectAll: 'Снять все',
    selectCache: (n) => `Выбрать кэш HF (${n})`,
    selectedSummary: 'Выбрано:',
    moveToTrash: 'Удалить в корзину',
    deletePermanent: 'Удалить навсегда',
  },
  drawer: {
    ariaLabel: (name) => `Информация о модели ${name}`,
    closeAria: 'Закрыть панель',
    fileSize: 'Размер файла',
    bytesUnit: 'байт',
    comfyStatus: 'Статус в ComfyUI',
    statusUsed: 'Используется',
    statusUnused: 'Не используется',
    usedInCount: (n) => `Воркфлоу: ${n}`,
    notFoundInCount: (n) => `Не найдена в ${n} воркфлоу`,
    pathInModels: 'Путь в папке models',
    revealInFolder: 'Открыть в папке',
    techHeader: 'Технические сведения и заголовок SafeTensors',
    metaTitle: 'Название (modelspec)',
    metaArch: 'Архитектура',
    metaBase: 'Базовая модель',
    metaPrecision: 'Точность / Квантизация',
    metaTensors: 'Количество тензоров',
    workflowsHeader: 'Использование в воркфлоу',
    matchReasonLabel: 'Критерий совпадения:',
    reasonRelPath: 'точное совпадение пути',
    reasonRepoFolder: 'совпадение по имени папки модели',
    reasonFilename: 'совпадение по имени файла',
    noWorkflowsText: (n) =>
      `Файл не упоминается ни в одном из ${n} просканированных JSON-воркфлоу.`,
    searchHeader: 'Поиск на Hugging Face, зеркалах и CivitAI',
    searchPlaceholder: 'Поисковый запрос модели...',
    searchBtn: 'Найти',
    searchingText: 'Запрос каталогов Hugging Face и CivitAI...',
    noExactRepo: (q) =>
      `Точный репозиторий по запросу «${q}» не найден. Используйте прямой поиск ниже.`,
    civitMatches: 'Совпадения на CivitAI',
    searchHf: 'Поиск на Hugging Face',
    searchMirror: 'Поиск на HF-Mirror',
    searchCivit: 'Поиск на CivitAI',
    mirrorLabel: 'Зеркало (HF-Mirror)',
    customFormTitle: 'Прикрепить свою ссылку или зеркало',
    savedBadge: 'Сохранено',
    customHfPlaceholder: 'Основная ссылка (например https://huggingface.co/...)',
    customMirrorPlaceholder: 'Зеркальная ссылка (например https://hf-mirror.com/...)',
    customNotePlaceholder: 'Краткая заметка: откуда скачана, для каких задач...',
    openLink: 'Открыть ссылку',
    openMirror: 'Открыть зеркало',
    saveBtn: 'Сохранить',
  },
  deleteModal: {
    ariaTrash: 'Подтверждение удаления в корзину',
    ariaPermanent: 'Подтверждение безвозвратного удаления',
    titleTrash: 'Переместить модели в корзину',
    titlePermanent: 'Удалить модели навсегда',
    closeAria: 'Закрыть окно',
    selectedFiles: 'Выбрано файлов',
    countUnit: 'шт.',
    freedSpace: 'Освободится места',
    moreFiles: (n) => `...и ещё ${n} файл(ов)`,
    usedWarning: (n) =>
      `Внимание: среди выбранных файлов есть используемые в воркфлоу (${n} шт.). Их удаление может нарушить работу ваших графов.`,
    fsAccessNote:
      'В режиме доступа к папке через браузер API браузера не имеет системной Корзины — файлы будут удалены напрямую с диска.',
    trashNote:
      'Файлы будут перемещены в Корзину Windows (на Linux/macOS — в резервную папку .comfy_trash), чтобы при необходимости вы могли их восстановить.',
    permanentWarning:
      'Внимание: файлы будут удалены с диска безвозвратно, минуя Корзину. Отменить это действие будет невозможно.',
    sampleModeNote:
      'Вы просматриваете пример структуры ComfyUI. Можно скачать готовый скрипт очистки или убрать выбранные строки из текущего списка.',
    readonlyModeNote:
      'Папка открыта в режиме только для чтения (ограничение безопасности браузера). Вы можете скачать скрипт для перемещения в Корзину или полного удаления.',
    psTrash: 'Скрипт в Корзину (.ps1)',
    psPerm: 'Удалить навсегда (.ps1)',
    shTrash: 'Скрипт в корзину (.sh)',
    shPerm: 'Удалить навсегда (.sh)',
    cancel: 'Отмена',
    processing: 'Обработка...',
    confirmTrash: 'Переместить в корзину',
    confirmPermanent: 'Удалить навсегда',
    dismissFromList: 'Убрать из списка',
  },
  settings: {
    windowTitle: 'Настройки — ComfyCleaner',
    heading: 'Настройки приложения',
    subtitle:
      'Выберите тему оформления и язык интерфейса. По умолчанию используются параметры системы.',
    themeLabel: 'Тема оформления',
    themeAuto: 'Тема устройства (авто)',
    themeDark: 'Тёмная тема',
    themeLight: 'Светлая тема',
    langLabel: 'Язык интерфейса',
    langAuto: 'Язык устройства (авто)',
    langRu: 'Русский',
    langEn: 'English',
    done: 'Сохранить',
  },
  cpp: {
    title: 'Сборка единого .exe на C++20 + CMake (без внешних DLL)',
    desc: 'Проект настроен со статическим рантаймом (/MT в MSVC и -static в MinGW), встроенной иконкой assets/app_icon.ico, поддержкой светлой и тёмной темы, RU/EN локализацией, корзиной Windows и поиском моделей через WinHTTP.',
    copyCode: 'Копировать код',
    copied: 'Скопировано',
    loading: 'Загрузка исходников...',
  },
  messages: {
    noModelsDir: 'В выбранной папке отсутствует подпапка models. Выберите корневую папку ComfyUI.',
    enterPathPrompt: 'Укажите путь к папке ComfyUI или выберите папку через кнопку «Обзор...».',
    scanError: 'Не удалось просканировать указанный путь.',
    serverUnreachable: 'Не удалось связаться с локальным сервером сканирования.',
    dropFolderError: 'Перетащите именно папку ComfyUI целиком.',
    movedToTrashToast: (count, size) => `Перемещено в корзину: ${count} · Освобождено ${size}`,
    deletedPermToast: (count, size) => `Удалено навсегда: ${count} · Освобождено ${size}`,
    deletedFilesToast: (count, size) => `Удалено файлов: ${count} · Освобождено ${size}`,
    dismissedToast: (count) => `Убрано из списка: ${count}`,
    revealBrowserFallback: (relPath) =>
      `Открытие Проводника доступно при сканировании по локальному пути. Путь: ${relPath}`,
    revealFailed: 'Не удалось открыть папку с файлом.',
    revealOpened: (name) => `Открыта папка с файлом: ${name}`,
    folderOpened: (label) => `Открыта папка: ${label}`,
    folderOpenFailed: 'Не удалось открыть указанную папку.',
    folderOpenBrowserFallback: (sub) =>
      `Открытие в Проводнике доступно при указании локального пути. Подпапка: ${sub}`,
  },
};

const EN: Strings = {
  nav: {
    unused: 'Unused',
    used: 'Used',
    folders: 'By Folder',
    cpp: 'C++ / CMake',
    ariaLabel: 'Analyzer sections',
    pickFolder: 'Select Folder',
    settings: 'Settings',
  },
  pathBar: {
    label: 'Path to ComfyUI root folder',
    placeholder: 'e.g. C:\\COMFY\\Comfy (1)\\ComfyUI or pick a folder manually',
    clearPath: 'Clear path',
    openWorkflowsLabel: 'Workflows folder',
    openWorkflowsTooltip: 'Open Workflows folder',
    openModelsLabel: 'Models folder',
    openModelsTooltip: 'Open Models folder',
    browse: 'Browse...',
    scan: 'Scan',
    scanning: 'Scanning...',
  },
  emptyState: {
    title: 'ComfyUI Models & Workflow Analyzer',
    descBefore:
      'Pick your ComfyUI root folder via "Browse...", drag and drop it here, or enter a local path and click "Scan". The tool inspects ',
    descMiddle: ' and ',
    descAfter: ', matches files against JSON workflows, and groups models by directory.',
    pickBtn: 'Select ComfyUI Folder',
    sampleBtn: 'Open Sample ComfyUI Workspace',
    sampleLoadedToast: 'Sample ComfyUI workspace loaded',
  },
  overview: {
    ariaLabel: 'Scan summary',
    workflows: 'JSON Workflows',
    totalModels: 'Total Models',
    usedModels: 'Used',
    unusedModels: 'Unused',
  },
  folders: {
    empty: 'No folder data yet. Run a ComfyUI scan first.',
    title: 'Storage Distribution Across models Subfolders',
    total: 'Total',
    usedShort: 'Used',
    unusedShort: 'Unused',
    occupied: 'Total size',
    reclaimable: 'Reclaimable',
    cleanAction: (n) => `Clean (${n})`,
    usedAction: (n) => `Used (${n})`,
  },
  table: {
    searchPlaceholder: 'Search model, folder, or architecture...',
    folderFilterAria: 'Filter by folder',
    allFolders: (n) => `All folders (${n})`,
    groupByFolder: (on) => `Group by folder: ${on ? 'ON' : 'OFF'}`,
    cacheToggle: (hidden, n) => (hidden ? `Cache: hidden (${n})` : `Cache: shown (${n})`),
    selectAllTitle: 'Select or clear all visible',
    colFolder: 'Folder',
    colModel: 'Model',
    colWorkflows: 'Workflows',
    colType: 'Type',
    colDetails: 'Actions',
    colSize: 'Size',
    emptyUnusedAllUsed: 'Great: all models in the models folder are referenced by your workflows.',
    emptyUsedNone: 'No model matches were found in scanned workflows yet.',
    emptyFiltered: 'No models match the active filters.',
    selectFolderAria: (f) => `Select entire folder ${f}`,
    selectModelAria: (n) => `Select ${n}`,
    selectedCountInFolder: (n) => `· ${n} selected`,
    cacheHint: 'HF service cache',
    workflowsCount: (n) => `${n} workflow(s)`,
    detailsBtn: 'Details',
    revealBtn: 'Show in folder',
    revealTitle: 'Open folder and select this file',
    selectAll: (n) => `Select all (${n})`,
    unselectAll: 'Clear selection',
    selectCache: (n) => `Select HF cache (${n})`,
    selectedSummary: 'Selected:',
    moveToTrash: 'Move to Trash',
    deletePermanent: 'Delete Permanently',
  },
  drawer: {
    ariaLabel: (name) => `Model details for ${name}`,
    closeAria: 'Close panel',
    fileSize: 'File size',
    bytesUnit: 'bytes',
    comfyStatus: 'ComfyUI Status',
    statusUsed: 'Used',
    statusUnused: 'Unused',
    usedInCount: (n) => `Workflows: ${n}`,
    notFoundInCount: (n) => `Not found in ${n} workflows`,
    pathInModels: 'Path inside models',
    revealInFolder: 'Show in folder',
    techHeader: 'Technical Info & SafeTensors Header',
    metaTitle: 'Title (modelspec)',
    metaArch: 'Architecture',
    metaBase: 'Base model',
    metaPrecision: 'Precision / Quantization',
    metaTensors: 'Tensor count',
    workflowsHeader: 'Workflow Usage',
    matchReasonLabel: 'Match reason:',
    reasonRelPath: 'exact relative path match',
    reasonRepoFolder: 'model repository folder match',
    reasonFilename: 'filename match',
    noWorkflowsText: (n) =>
      `File is not referenced in any of the ${n} scanned JSON workflows.`,
    searchHeader: 'Search on Hugging Face, Mirrors & CivitAI',
    searchPlaceholder: 'Model search query...',
    searchBtn: 'Search',
    searchingText: 'Querying Hugging Face and CivitAI catalogs...',
    noExactRepo: (q) =>
      `No exact repository match for "${q}". Use the direct search links below.`,
    civitMatches: 'CivitAI Matches',
    searchHf: 'Search Hugging Face',
    searchMirror: 'Search HF-Mirror',
    searchCivit: 'Search CivitAI',
    mirrorLabel: 'Mirror (HF-Mirror)',
    customFormTitle: 'Attach Custom Link or Mirror',
    savedBadge: 'Saved',
    customHfPlaceholder: 'Primary URL (e.g. https://huggingface.co/...)',
    customMirrorPlaceholder: 'Mirror URL (e.g. https://hf-mirror.com/...)',
    customNotePlaceholder: 'Short note: source, intended workflows...',
    openLink: 'Open link',
    openMirror: 'Open mirror',
    saveBtn: 'Save',
  },
  deleteModal: {
    ariaTrash: 'Confirm move to trash',
    ariaPermanent: 'Confirm permanent deletion',
    titleTrash: 'Move Models to Trash',
    titlePermanent: 'Delete Models Permanently',
    closeAria: 'Close dialog',
    selectedFiles: 'Selected files',
    countUnit: 'files',
    freedSpace: 'Space to reclaim',
    moreFiles: (n) => `...and ${n} more file(s)`,
    usedWarning: (n) =>
      `Warning: ${n} of the selected file(s) are currently used by workflows. Deleting them may break your graphs.`,
    fsAccessNote:
      'Browser File System Access does not expose the OS Recycle Bin — files will be removed directly from disk.',
    trashNote:
      'Files will be moved to the Windows Recycle Bin (or .comfy_trash backup folder on Linux/macOS) so you can restore them later.',
    permanentWarning:
      'Warning: files will be permanently deleted from disk, bypassing Trash. This action cannot be undone.',
    sampleModeNote:
      'You are viewing a sample ComfyUI workspace. You can download a cleanup script or remove these entries from the list.',
    readonlyModeNote:
      'Folder opened in read-only browser mode. Download a cleanup script below to move files to Trash or delete permanently.',
    psTrash: 'Move to Trash Script (.ps1)',
    psPerm: 'Delete Permanently (.ps1)',
    shTrash: 'Move to Trash Script (.sh)',
    shPerm: 'Delete Permanently (.sh)',
    cancel: 'Cancel',
    processing: 'Processing...',
    confirmTrash: 'Move to Trash',
    confirmPermanent: 'Delete Permanently',
    dismissFromList: 'Remove from list',
  },
  settings: {
    windowTitle: 'Settings — ComfyCleaner',
    heading: 'Application Settings',
    subtitle:
      'Select your preferred theme and interface language. System settings are used by default.',
    themeLabel: 'Appearance theme',
    themeAuto: 'Device theme (auto)',
    themeDark: 'Dark theme',
    themeLight: 'Light theme',
    langLabel: 'Interface language',
    langAuto: 'Device language (auto)',
    langRu: 'Russian (Русский)',
    langEn: 'English',
    done: 'Save',
  },
  cpp: {
    title: 'Single-File C++20 + CMake Executable (Zero External DLLs)',
    desc: 'Configured with static runtime (/MT on MSVC, -static on MinGW), embedded assets/app_icon.ico, light & dark themes, RU/EN localization, Windows Recycle Bin support, and WinHTTP catalog lookup.',
    copyCode: 'Copy code',
    copied: 'Copied',
    loading: 'Loading sources...',
  },
  messages: {
    noModelsDir: 'No models subfolder found in the selected directory. Pick your ComfyUI root folder.',
    enterPathPrompt: 'Enter your ComfyUI folder path or click "Browse..." to select it.',
    scanError: 'Failed to scan the specified path.',
    serverUnreachable: 'Could not reach the local scan server.',
    dropFolderError: 'Please drag and drop the entire ComfyUI root folder.',
    movedToTrashToast: (count, size) => `Moved to Trash: ${count} · Freed ${size}`,
    deletedPermToast: (count, size) => `Deleted permanently: ${count} · Freed ${size}`,
    deletedFilesToast: (count, size) => `Deleted files: ${count} · Freed ${size}`,
    dismissedToast: (count) => `Removed from list: ${count}`,
    revealBrowserFallback: (relPath) =>
      `Reveal in folder requires scanning via a local path. Path: ${relPath}`,
    revealFailed: 'Failed to open folder for this file.',
    revealOpened: (name) => `Opened folder for: ${name}`,
    folderOpened: (label) => `Opened folder: ${label}`,
    folderOpenFailed: 'Failed to open the requested folder.',
    folderOpenBrowserFallback: (sub) =>
      `Opening in Explorer requires a local folder path. Subfolder: ${sub}`,
  },
};

export function getStrings(lang: ResolvedLanguage): Strings {
  return lang === 'en' ? EN : RU;
}
