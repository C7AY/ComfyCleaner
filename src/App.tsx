import React, { useCallback, useEffect, useMemo, useRef, useState } from 'react';
import { FolderUp, Layers, AlertCircle } from 'lucide-react';
import { CppExportView } from './components/CppExportView';
import { DeleteConfirmModal } from './components/DeleteConfirmModal';
import { FolderBreakdown } from './components/FolderBreakdown';
import { ModelInspectorDrawer } from './components/ModelInspectorDrawer';
import { ModelTable } from './components/ModelTable';
import { PathBar } from './components/PathBar';
import { SettingsModal } from './components/SettingsModal';
import { StatusOverview } from './components/StatusOverview';
import { TopBar } from './components/TopBar';
import type {
  AppLanguage,
  AppTheme,
  CustomModelNote,
  DeleteMode,
  ModelItem,
  ScanResult,
  TabView,
} from './types/comfy';
import { getStrings, resolveLanguage, resolveTheme } from './utils/i18n';
import { buildSampleComfyScan } from './utils/sampleWorkspace';
import {
  buildFolderSummaries,
  collectEntriesFromDataTransfer,
  collectEntriesFromDirectoryHandle,
  collectEntriesFromFileList,
  formatBytes,
  processBrowserEntries,
} from './utils/scanner';

const CUSTOM_NOTES_STORAGE_KEY = 'comfycleaner_custom_notes_v1';
const LAST_PATH_STORAGE_KEY = 'comfycleaner_last_path_v1';
const THEME_STORAGE_KEY = 'comfycleaner_theme_v1';
const LANG_STORAGE_KEY = 'comfycleaner_lang_v1';

export default function App() {
  const initialSavedPathRef = useRef<string | null>(
    typeof window !== 'undefined' ? localStorage.getItem(LAST_PATH_STORAGE_KEY) : null
  );

  const [pathValue, setPathValue] = useState<string>(() => {
    return initialSavedPathRef.current?.trim() || 'C:\\COMFY\\Comfy (1)\\ComfyUI';
  });

  const [themePref, setThemePref] = useState<AppTheme>(() => {
    const raw = localStorage.getItem(THEME_STORAGE_KEY);
    return raw === 'dark' || raw === 'light' || raw === 'auto' ? raw : 'auto';
  });

  const [langPref, setLangPref] = useState<AppLanguage>(() => {
    const raw = localStorage.getItem(LANG_STORAGE_KEY);
    return raw === 'ru' || raw === 'en' || raw === 'auto' ? raw : 'auto';
  });

  const [systemEpoch, setSystemEpoch] = useState(0);

  const resolvedTheme = useMemo(() => {
    void systemEpoch;
    return resolveTheme(themePref);
  }, [themePref, systemEpoch]);

  const resolvedLang = useMemo(() => {
    void systemEpoch;
    return resolveLanguage(langPref);
  }, [langPref, systemEpoch]);

  const t = useMemo(() => getStrings(resolvedLang), [resolvedLang]);

  const [activeTab, setActiveTab] = useState<TabView>('unused');
  const [folderFilter, setFolderFilter] = useState<string>('all');
  const [scanResult, setScanResult] = useState<ScanResult | null>(null);
  const [selectedIds, setSelectedIds] = useState<Set<string>>(new Set());
  const [inspectedModelId, setInspectedModelId] = useState<string | null>(null);
  const [settingsOpen, setSettingsOpen] = useState(false);

  const [isScanning, setIsScanning] = useState(false);
  const [scanProgressText, setScanProgressText] = useState<string>('');
  const [errorMsg, setErrorMsg] = useState<string | null>(null);
  const [toastMsg, setToastMsg] = useState<string | null>(null);

  const [deleteModalOpen, setDeleteModalOpen] = useState(false);
  const [deleteMode, setDeleteMode] = useState<DeleteMode>('trash');
  const [isDeleting, setIsDeleting] = useState(false);
  const [isDragOver, setIsDragOver] = useState(false);

  const [customNotes, setCustomNotes] = useState<Record<string, CustomModelNote>>(() => {
    try {
      const raw = localStorage.getItem(CUSTOM_NOTES_STORAGE_KEY);
      return raw ? (JSON.parse(raw) as Record<string, CustomModelNote>) : {};
    } catch {
      return {};
    }
  });

  const fileInputRef = useRef<HTMLInputElement | null>(null);
  const dirHandleRef = useRef<FileSystemDirectoryHandle | null>(null);
  const deleteCallbacksRef = useRef<Map<string, () => Promise<void>>>(new Map());
  const autoScannedRef = useRef(false);

  const showToast = useCallback((msg: string) => {
    setToastMsg(msg);
    setTimeout(() => {
      setToastMsg((cur) => (cur === msg ? null : cur));
    }, 3200);
  }, []);

  // Apply light/dark root class & listen for OS theme/language changes
  useEffect(() => {
    const root = document.documentElement;
    root.classList.remove('dark', 'light');
    root.classList.add(resolvedTheme);
    root.lang = resolvedLang;
  }, [resolvedTheme, resolvedLang]);

  useEffect(() => {
    localStorage.setItem(THEME_STORAGE_KEY, themePref);
  }, [themePref]);

  useEffect(() => {
    localStorage.setItem(LANG_STORAGE_KEY, langPref);
  }, [langPref]);

  useEffect(() => {
    const mq = window.matchMedia?.('(prefers-color-scheme: dark)');
    const bump = () => setSystemEpoch((n) => n + 1);
    mq?.addEventListener?.('change', bump);
    window.addEventListener('languagechange', bump);
    return () => {
      mq?.removeEventListener?.('change', bump);
      window.removeEventListener('languagechange', bump);
    };
  }, []);

  useEffect(() => {
    const trimmed = pathValue.trim();
    if (trimmed) {
      localStorage.setItem(LAST_PATH_STORAGE_KEY, trimmed);
    } else {
      localStorage.removeItem(LAST_PATH_STORAGE_KEY);
    }
  }, [pathValue]);

  const applyScanResult = useCallback((result: ScanResult, callbacks?: Map<string, () => Promise<void>>) => {
    setScanResult(result);
    deleteCallbacksRef.current = callbacks ?? new Map();
    // Pre-select non-cache unused models by default; keep used models unchecked
    const initialSelected = new Set(
      result.models.filter((m) => !m.used && !m.isCacheOrMeta).map((m) => m.id)
    );
    setSelectedIds(initialSelected);
    setFolderFilter('all');
    setErrorMsg(null);
  }, []);

  const handleScanDirectoryHandle = async (handle: FileSystemDirectoryHandle) => {
    setIsScanning(true);
    setErrorMsg(null);
    setScanProgressText(t.pathBar.scanning);
    try {
      const entries = await collectEntriesFromDirectoryHandle(handle, setScanProgressText);
      const { scanResult: result, deleteCallbacks } = await processBrowserEntries(
        handle.name,
        entries,
        'fs-access',
        true,
        setScanProgressText
      );
      if (!result.hasModelsDir) {
        setErrorMsg(t.messages.noModelsDir);
      }
      setPathValue(handle.name);
      applyScanResult(result, deleteCallbacks);
    } catch (err) {
      setErrorMsg(err instanceof Error ? err.message : t.messages.scanError);
    } finally {
      setIsScanning(false);
      setScanProgressText('');
    }
  };

  const handlePickFolder = async () => {
    setErrorMsg(null);
    const picker = (window as unknown as {
      showDirectoryPicker?: (opts?: { mode?: 'read' | 'readwrite' }) => Promise<FileSystemDirectoryHandle>;
    }).showDirectoryPicker;

    if (typeof picker === 'function') {
      try {
        const handle = await picker({ mode: 'readwrite' });
        dirHandleRef.current = handle;
        await handleScanDirectoryHandle(handle);
        return;
      } catch (err) {
        if (err instanceof DOMException && err.name === 'AbortError') {
          return;
        }
      }
    }

    fileInputRef.current?.click();
  };

  const handleWebkitFolderChange = async (e: React.ChangeEvent<HTMLInputElement>) => {
    const files = e.target.files;
    if (!files || files.length === 0) return;

    setIsScanning(true);
    setErrorMsg(null);
    setScanProgressText(t.pathBar.scanning);
    try {
      const { rootName, entries } = collectEntriesFromFileList(files);
      const { scanResult: result } = await processBrowserEntries(
        rootName,
        entries,
        'webkit-readonly',
        false,
        setScanProgressText
      );
      if (!result.hasModelsDir) {
        setErrorMsg(t.messages.noModelsDir);
      }
      dirHandleRef.current = null;
      setPathValue(rootName);
      applyScanResult(result);
    } catch (err) {
      setErrorMsg(err instanceof Error ? err.message : t.messages.scanError);
    } finally {
      setIsScanning(false);
      setScanProgressText('');
      e.target.value = '';
    }
  };

  const runPathScan = useCallback(
    async (rawTargetPath: string, opts?: { silentOnNotFound?: boolean }) => {
      const trimmed = rawTargetPath.trim();
      if (!trimmed) {
        if (!opts?.silentOnNotFound) {
          setErrorMsg(t.messages.enterPathPrompt);
        }
        return;
      }

      if (dirHandleRef.current && trimmed === dirHandleRef.current.name) {
        await handleScanDirectoryHandle(dirHandleRef.current);
        return;
      }

      setIsScanning(true);
      if (!opts?.silentOnNotFound) {
        setErrorMsg(null);
      }
      setScanProgressText(t.pathBar.scanning);
      try {
        const res = await fetch('/api/scan', {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({ comfyPath: trimmed }),
        });
        const payload = (await res.json()) as ScanResult & { error?: string; code?: string };
        if (!res.ok) {
          if (opts?.silentOnNotFound && res.status === 404) {
            return;
          }
          setErrorMsg(payload.error || t.messages.scanError);
          return;
        }
        dirHandleRef.current = null;
        applyScanResult(payload);
      } catch {
        if (!opts?.silentOnNotFound) {
          setErrorMsg(t.messages.serverUnreachable);
        }
      } finally {
        setIsScanning(false);
        setScanProgressText('');
      }
    },
    [applyScanResult, t]
  );

  // Auto-scan on startup when a saved path was already persisted
  useEffect(() => {
    if (autoScannedRef.current) return;
    autoScannedRef.current = true;
    const saved = initialSavedPathRef.current?.trim();
    if (saved) {
      void runPathScan(saved, { silentOnNotFound: true });
    }
  }, [runPathScan]);

  const handleScanByPath = () => {
    void runPathScan(pathValue);
  };

  const handleDropFolder = async (e: React.DragEvent<HTMLDivElement>) => {
    e.preventDefault();
    setIsDragOver(false);
    if (!e.dataTransfer?.items || e.dataTransfer.items.length === 0) return;

    setIsScanning(true);
    setErrorMsg(null);
    setScanProgressText(t.pathBar.scanning);
    try {
      const collected = await collectEntriesFromDataTransfer(e.dataTransfer.items);
      if (!collected) {
        setErrorMsg(t.messages.dropFolderError);
        return;
      }
      const { scanResult: result } = await processBrowserEntries(
        collected.rootName,
        collected.entries,
        'webkit-readonly',
        false,
        setScanProgressText
      );
      if (!result.hasModelsDir) {
        setErrorMsg(t.messages.noModelsDir);
      }
      dirHandleRef.current = null;
      setPathValue(collected.rootName);
      applyScanResult(result);
    } catch (err) {
      setErrorMsg(err instanceof Error ? err.message : t.messages.scanError);
    } finally {
      setIsScanning(false);
      setScanProgressText('');
    }
  };

  const handleLoadSample = () => {
    const sample = buildSampleComfyScan();
    dirHandleRef.current = null;
    setPathValue(sample.rootPath);
    applyScanResult(sample);
    showToast(t.emptyState.sampleLoadedToast);
  };

  const handleToggleSelect = (id: string) => {
    setSelectedIds((prev) => {
      const next = new Set(prev);
      if (next.has(id)) next.delete(id);
      else next.add(id);
      return next;
    });
  };

  const handleToggleFolderSelect = (ids: string[], select: boolean) => {
    setSelectedIds((prev) => {
      const next = new Set(prev);
      for (const id of ids) {
        if (select) next.add(id);
        else next.delete(id);
      }
      return next;
    });
  };

  const handleSelectAllVisible = (ids: string[]) => {
    setSelectedIds((prev) => {
      const next = new Set(prev);
      ids.forEach((id) => next.add(id));
      return next;
    });
  };

  const handleUnselectAllVisible = (ids: string[]) => {
    setSelectedIds((prev) => {
      const next = new Set(prev);
      ids.forEach((id) => next.delete(id));
      return next;
    });
  };

  const selectedItemsForActiveTab = useMemo(() => {
    if (!scanResult) return [];
    const wantUsed = activeTab === 'used';
    return scanResult.models.filter((m) => m.used === wantUsed && selectedIds.has(m.id));
  }, [scanResult, activeTab, selectedIds]);

  const removeModelsFromState = (deletedIds: Set<string>) => {
    setScanResult((prev) => {
      if (!prev) return null;
      const remaining = prev.models.filter((m) => !deletedIds.has(m.id));
      const usedModels = remaining.filter((m) => m.used);
      const unusedModels = remaining.filter((m) => !m.used);
      return {
        ...prev,
        totalModelsCount: remaining.length,
        usedModelsCount: usedModels.length,
        unusedModelsCount: unusedModels.length,
        totalBytes: remaining.reduce((a, b) => a + b.sizeBytes, 0),
        usedBytes: usedModels.reduce((a, b) => a + b.sizeBytes, 0),
        unusedBytes: unusedModels.reduce((a, b) => a + b.sizeBytes, 0),
        models: remaining,
        folders: buildFolderSummaries(remaining),
      };
    });
    setSelectedIds((prev) => {
      const next = new Set(prev);
      deletedIds.forEach((id) => next.delete(id));
      return next;
    });
  };

  const handleConfirmDirectDelete = async (mode: DeleteMode) => {
    if (!scanResult || selectedItemsForActiveTab.length === 0) return;
    setIsDeleting(true);
    try {
      if (scanResult.sourceMode === 'server') {
        const res = await fetch('/api/delete', {
          method: 'POST',
          headers: { 'Content-Type': 'application/json' },
          body: JSON.stringify({
            comfyPath: scanResult.rootPath,
            relPaths: selectedItemsForActiveTab.map((i) => i.relPath),
            mode,
          }),
        });
        const payload = (await res.json()) as {
          deletedCount: number;
          freedBytes: number;
          deletedRelPaths: string[];
          error?: string;
        };
        if (!res.ok) {
          setErrorMsg(payload.error || t.messages.scanError);
          return;
        }
        removeModelsFromState(new Set(payload.deletedRelPaths));
        showToast(
          mode === 'trash'
            ? t.messages.movedToTrashToast(payload.deletedCount, formatBytes(payload.freedBytes))
            : t.messages.deletedPermToast(payload.deletedCount, formatBytes(payload.freedBytes))
        );
      } else if (scanResult.sourceMode === 'fs-access') {
        const deletedIds = new Set<string>();
        let freedBytes = 0;
        for (const item of selectedItemsForActiveTab) {
          const cb = deleteCallbacksRef.current.get(item.relPath);
          if (cb) {
            try {
              await cb();
              deletedIds.add(item.id);
              freedBytes += item.sizeBytes;
            } catch {
              // skip file if permission denied
            }
          }
        }
        removeModelsFromState(deletedIds);
        showToast(t.messages.deletedFilesToast(deletedIds.size, formatBytes(freedBytes)));
      }
      setDeleteModalOpen(false);
    } finally {
      setIsDeleting(false);
    }
  };

  const handleDismissFromListOnly = () => {
    const ids = new Set(selectedItemsForActiveTab.map((i) => i.id));
    removeModelsFromState(ids);
    setDeleteModalOpen(false);
    showToast(t.messages.dismissedToast(ids.size));
  };

  const handleSaveCustomNote = (modelId: string, note: CustomModelNote) => {
    setCustomNotes((prev) => {
      const next = { ...prev, [modelId]: note };
      localStorage.setItem(CUSTOM_NOTES_STORAGE_KEY, JSON.stringify(next));
      return next;
    });
  };

  const handleRevealFile = async (model: ModelItem) => {
    const relDisplay = `models/${model.relPath}`;
    if (!scanResult || scanResult.sourceMode !== 'server') {
      try {
        await navigator.clipboard.writeText(relDisplay);
      } catch {
        // ignore clipboard error in restricted context
      }
      showToast(t.messages.revealBrowserFallback(relDisplay));
      return;
    }

    try {
      const res = await fetch('/api/reveal-file', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
          comfyPath: scanResult.rootPath,
          relPath: model.relPath,
        }),
      });
      if (!res.ok) {
        showToast(t.messages.revealFailed);
        return;
      }
      showToast(t.messages.revealOpened(model.name));
    } catch {
      showToast(t.messages.revealFailed);
    }
  };

  const handleOpenSubfolder = async (target: 'workflows' | 'models') => {
    const candidatePath =
      scanResult?.sourceMode === 'server' ? scanResult.rootPath : pathValue.trim();

    if (!candidatePath) {
      showToast(t.messages.enterPathPrompt);
      return;
    }

    if (
      scanResult &&
      scanResult.sourceMode !== 'server' &&
      candidatePath === scanResult.rootName
    ) {
      showToast(
        t.messages.folderOpenBrowserFallback(
          target === 'workflows' ? 'user/default/workflows' : 'models'
        )
      );
      return;
    }

    try {
      const res = await fetch('/api/open-folder', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ comfyPath: candidatePath, target }),
      });
      if (!res.ok) {
        const payload = (await res.json().catch(() => ({}))) as { error?: string };
        showToast(payload.error || t.messages.folderOpenFailed);
        return;
      }
      showToast(
        t.messages.folderOpened(
          target === 'workflows' ? t.pathBar.openWorkflowsLabel : t.pathBar.openModelsLabel
        )
      );
    } catch {
      showToast(t.messages.folderOpenFailed);
    }
  };

  const inspectedModel: ModelItem | null = useMemo(() => {
    if (!scanResult || !inspectedModelId) return null;
    return scanResult.models.find((m) => m.id === inspectedModelId) || null;
  }, [scanResult, inspectedModelId]);

  return (
    <div
      id="top"
      onDragOver={(e) => {
        e.preventDefault();
        setIsDragOver(true);
      }}
      onDragLeave={() => setIsDragOver(false)}
      onDrop={handleDropFolder}
      className="min-h-screen bg-[var(--bg-canvas)] text-[var(--text-primary)]"
    >
      {/* Hidden webkitdirectory input fallback */}
      <input
        ref={fileInputRef}
        type="file"
        webkitdirectory=""
        multiple
        onChange={handleWebkitFolderChange}
        className="hidden"
      />

      <TopBar
        activeTab={activeTab}
        onTabChange={(tab) => setActiveTab(tab)}
        onQuickPickFolder={handlePickFolder}
        onOpenSettings={() => setSettingsOpen(true)}
        isScanning={isScanning}
        unusedCount={scanResult?.unusedModelsCount}
        usedCount={scanResult?.usedModelsCount}
        foldersCount={scanResult?.folders.length}
        t={t}
      />

      <main className="mx-auto max-w-[1440px] space-y-5 px-4 py-6 sm:px-6 lg:px-8">
        <PathBar
          pathValue={pathValue}
          onPathChange={setPathValue}
          onScanByPath={handleScanByPath}
          onPickFolder={handlePickFolder}
          onOpenSubfolder={handleOpenSubfolder}
          isScanning={isScanning}
          scanProgressText={scanProgressText}
          t={t}
        />

        {errorMsg && (
          <div
            role="alert"
            className="flex items-start gap-3 rounded-xl border border-[#EF4444]/35 bg-[#EF4444]/10 px-4 py-3.5 text-sm text-[var(--text-danger-soft)]"
          >
            <AlertCircle className="mt-0.5 h-4 w-4 shrink-0 text-[#EF4444]" aria-hidden="true" />
            <div className="flex-1 leading-relaxed">{errorMsg}</div>
          </div>
        )}

        {activeTab === 'cpp' ? (
          <CppExportView t={t} />
        ) : !scanResult ? (
          <section
            className={`flex flex-col items-center justify-center rounded-xl border border-dashed px-6 py-16 text-center transition-colors ${
              isDragOver
                ? 'border-[#5B6EF5] bg-[#5B6EF5]/10'
                : 'border-[var(--border-strong)] bg-[var(--bg-surface)]'
            }`}
          >
            <div className="flex h-14 w-14 items-center justify-center rounded-xl border border-[var(--border-subtle)] bg-[var(--bg-elevated)] text-[#5B6EF5]">
              <FolderUp className="h-6 w-6" aria-hidden="true" />
            </div>

            <h1 className="mt-5 font-display text-xl font-bold text-[var(--text-primary)] text-balance">
              {t.emptyState.title}
            </h1>
            <p className="mt-2 max-w-xl text-sm leading-relaxed text-[var(--text-secondary)]">
              {t.emptyState.descBefore}
              <span className="font-mono text-[var(--text-code)]">models</span>
              {t.emptyState.descMiddle}
              <span className="font-mono text-[var(--text-code)]">user</span>
              {t.emptyState.descAfter}
            </p>

            <div className="mt-6 flex flex-wrap items-center justify-center gap-3">
              <button
                type="button"
                onClick={handlePickFolder}
                disabled={isScanning}
                className="inline-flex h-11 items-center gap-2 rounded-lg bg-[#5B6EF5] px-5 text-sm font-semibold text-white transition-colors hover:bg-[#6E7FF8] cursor-pointer"
              >
                <FolderUp className="h-4 w-4" aria-hidden="true" />
                <span>{t.emptyState.pickBtn}</span>
              </button>

              <button
                type="button"
                onClick={handleLoadSample}
                disabled={isScanning}
                className="inline-flex h-11 items-center gap-2 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-4 text-sm font-medium text-[var(--text-primary)] transition-colors hover:bg-[var(--bg-btn-secondary-hover)] cursor-pointer"
              >
                <Layers className="h-4 w-4 text-[var(--text-secondary)]" aria-hidden="true" />
                <span>{t.emptyState.sampleBtn}</span>
              </button>
            </div>
          </section>
        ) : (
          <>
            <StatusOverview scan={scanResult} onSelectTab={(tab) => setActiveTab(tab)} t={t} />

            {activeTab === 'folders' ? (
              <FolderBreakdown
                folders={scanResult.folders}
                onOpenFolderInTab={(folder, tab) => {
                  setFolderFilter(folder);
                  setActiveTab(tab);
                }}
                t={t}
              />
            ) : (
              <ModelTable
                mode={activeTab}
                models={scanResult.models}
                selectedIds={selectedIds}
                onToggleSelect={handleToggleSelect}
                onToggleFolderSelect={handleToggleFolderSelect}
                onSelectAllVisible={handleSelectAllVisible}
                onUnselectAllVisible={handleUnselectAllVisible}
                onInspectModel={(m) => setInspectedModelId(m.id)}
                onRequestDelete={(mode) => {
                  setDeleteMode(mode);
                  setDeleteModalOpen(true);
                }}
                folderFilter={folderFilter}
                onFolderFilterChange={setFolderFilter}
                onRevealFile={handleRevealFile}
                t={t}
              />
            )}
          </>
        )}
      </main>

      <ModelInspectorDrawer
        model={inspectedModel}
        totalWorkflows={scanResult?.workflowCount || 0}
        customNote={inspectedModel ? customNotes[inspectedModel.id] : undefined}
        onSaveCustomNote={handleSaveCustomNote}
        onClose={() => setInspectedModelId(null)}
        onRevealFile={handleRevealFile}
        t={t}
      />

      <DeleteConfirmModal
        isOpen={deleteModalOpen}
        deleteMode={deleteMode}
        items={selectedItemsForActiveTab}
        rootPath={scanResult?.rootPath || pathValue}
        sourceMode={scanResult?.sourceMode || 'webkit-readonly'}
        canDeleteDirectly={scanResult?.canDeleteDirectly ?? false}
        isDeleting={isDeleting}
        onConfirmDirectDelete={handleConfirmDirectDelete}
        onDismissFromListOnly={handleDismissFromListOnly}
        onClose={() => setDeleteModalOpen(false)}
        t={t}
      />

      <SettingsModal
        isOpen={settingsOpen}
        themePref={themePref}
        langPref={langPref}
        onThemeChange={setThemePref}
        onLangChange={setLangPref}
        onClose={() => setSettingsOpen(false)}
        t={t}
      />

      {toastMsg && (
        <div
          role="status"
          className="fixed bottom-5 right-5 z-50 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-elevated)] px-4 py-2.5 text-xs font-medium text-[var(--text-primary)] shadow-xl"
        >
          {toastMsg}
        </div>
      )}
    </div>
  );
}
