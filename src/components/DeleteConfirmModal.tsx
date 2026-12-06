import React from 'react';
import { AlertTriangle, Download, Loader2, Trash, Trash2, X } from 'lucide-react';
import type { DeleteMode, ModelItem, ScanSourceMode } from '../types/comfy';
import type { Strings } from '../utils/i18n';
import { formatBytes, generateCleanupScript } from '../utils/scanner';

interface DeleteConfirmModalProps {
  isOpen: boolean;
  deleteMode: DeleteMode;
  items: ModelItem[];
  rootPath: string;
  sourceMode: ScanSourceMode;
  canDeleteDirectly: boolean;
  isDeleting: boolean;
  onConfirmDirectDelete: (mode: DeleteMode) => void;
  onDismissFromListOnly: () => void;
  onClose: () => void;
  t: Strings;
}

export const DeleteConfirmModal: React.FC<DeleteConfirmModalProps> = ({
  isOpen,
  deleteMode,
  items,
  rootPath,
  sourceMode,
  canDeleteDirectly,
  isDeleting,
  onConfirmDirectDelete,
  onDismissFromListOnly,
  onClose,
  t,
}) => {
  if (!isOpen) return null;

  const isTrash = deleteMode === 'trash';
  const totalBytes = items.reduce((sum, item) => sum + item.sizeBytes, 0);
  const usedItemsCount = items.filter((item) => item.used).length;

  const downloadScript = (platform: 'powershell' | 'bash') => {
    const content = generateCleanupScript(
      rootPath,
      items.map((i) => i.relPath),
      platform,
      deleteMode
    );
    const blob = new Blob([content], { type: 'text/plain;charset=utf-8' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a');
    a.href = url;
    a.download =
      platform === 'powershell'
        ? isTrash
          ? 'comfy_move_to_trash.ps1'
          : 'comfy_delete_permanent.ps1'
        : isTrash
        ? 'comfy_move_to_trash.sh'
        : 'comfy_delete_permanent.sh';
    document.body.appendChild(a);
    a.click();
    a.remove();
    URL.revokeObjectURL(url);
  };

  return (
    <div
      className="fixed inset-0 z-50 flex items-center justify-center bg-black/65 p-4 backdrop-blur-[2px]"
      onClick={onClose}
      role="dialog"
      aria-modal="true"
      aria-label={isTrash ? t.deleteModal.ariaTrash : t.deleteModal.ariaPermanent}
    >
      <div
        className="w-full max-w-lg rounded-xl border border-[var(--border-strong)] bg-[var(--bg-surface)] shadow-2xl"
        onClick={(e) => e.stopPropagation()}
      >
        <div className="flex items-center justify-between border-b border-[var(--border-subtle)] px-6 py-4">
          <div className="flex items-center gap-2.5">
            {isTrash ? (
              <Trash className="h-5 w-5 text-[#5B6EF5]" aria-hidden="true" />
            ) : (
              <AlertTriangle className="h-5 w-5 text-[#EF4444]" aria-hidden="true" />
            )}
            <h2 className="font-display text-base font-bold text-[var(--text-primary)]">
              {isTrash ? t.deleteModal.titleTrash : t.deleteModal.titlePermanent}
            </h2>
          </div>
          <button
            type="button"
            onClick={onClose}
            aria-label={t.deleteModal.closeAria}
            className="flex h-8 w-8 items-center justify-center rounded-md text-[var(--text-secondary)] hover:bg-[var(--bg-hover)] hover:text-[var(--text-primary)] cursor-pointer"
          >
            <X className="h-4 w-4" />
          </button>
        </div>

        <div className="space-y-4 px-6 py-5">
          <div className="rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-canvas)] p-4">
            <div className="flex items-center justify-between text-sm">
              <span className="text-[var(--text-secondary)]">{t.deleteModal.selectedFiles}</span>
              <span className="font-mono font-semibold tabular-nums text-[var(--text-primary)]">
                {items.length} {t.deleteModal.countUnit}
              </span>
            </div>
            <div className="mt-2 flex items-center justify-between text-sm">
              <span className="text-[var(--text-secondary)]">{t.deleteModal.freedSpace}</span>
              <span
                className={`font-mono font-semibold tabular-nums ${
                  isTrash ? 'text-[var(--text-accent-soft)]' : 'text-[var(--text-danger-soft)]'
                }`}
              >
                {formatBytes(totalBytes)}
              </span>
            </div>
          </div>

          {usedItemsCount > 0 && (
            <div className="flex items-start gap-2.5 rounded-lg border border-[#F59E0B]/45 bg-[#F59E0B]/10 p-3 text-xs leading-relaxed text-[#F59E0B]">
              <AlertTriangle className="mt-0.5 h-4 w-4 shrink-0" aria-hidden="true" />
              <span>{t.deleteModal.usedWarning(usedItemsCount)}</span>
            </div>
          )}

          <div className="max-h-44 overflow-y-auto rounded-lg border border-[var(--border-subtle)] bg-[var(--bg-canvas)] p-2.5">
            <ul className="space-y-1">
              {items.slice(0, 50).map((item) => (
                <li
                  key={item.id}
                  className="flex items-center justify-between gap-3 rounded px-2 py-1 text-xs"
                >
                  <span className="truncate font-mono text-[var(--text-code)]">{item.relPath}</span>
                  <span className="shrink-0 font-mono tabular-nums text-[var(--text-secondary)]">
                    {formatBytes(item.sizeBytes)}
                  </span>
                </li>
              ))}
              {items.length > 50 && (
                <li className="px-2 py-1 text-xs text-[var(--text-muted)]">
                  {t.deleteModal.moreFiles(items.length - 50)}
                </li>
              )}
            </ul>
          </div>

          {canDeleteDirectly ? (
            isTrash ? (
              <p className="text-xs leading-relaxed text-[var(--text-secondary)]">
                {sourceMode === 'fs-access' ? t.deleteModal.fsAccessNote : t.deleteModal.trashNote}
              </p>
            ) : (
              <div className="rounded-lg border border-[#A83842]/50 bg-[var(--bg-danger-subtle)] p-3 text-xs leading-relaxed text-[var(--text-danger-soft)]">
                {t.deleteModal.permanentWarning}
              </div>
            )
          ) : (
            <div className="space-y-3 rounded-lg border border-[#5B6EF5]/30 bg-[#5B6EF5]/10 p-3.5 text-xs text-[var(--text-code)]">
              <p className="leading-relaxed">
                {sourceMode === 'sample'
                  ? t.deleteModal.sampleModeNote
                  : t.deleteModal.readonlyModeNote}
              </p>
              <div className="flex flex-wrap gap-2">
                <button
                  type="button"
                  onClick={() => downloadScript('powershell')}
                  className="inline-flex h-8 items-center gap-1.5 rounded-md border border-[var(--border-strong)] bg-[var(--bg-surface)] px-3 text-xs font-medium text-[var(--text-primary)] hover:bg-[var(--bg-hover)] cursor-pointer"
                >
                  <Download className="h-3.5 w-3.5 text-[var(--text-accent-soft)]" />
                  <span>{isTrash ? t.deleteModal.psTrash : t.deleteModal.psPerm}</span>
                </button>
                <button
                  type="button"
                  onClick={() => downloadScript('bash')}
                  className="inline-flex h-8 items-center gap-1.5 rounded-md border border-[var(--border-strong)] bg-[var(--bg-surface)] px-3 text-xs font-medium text-[var(--text-primary)] hover:bg-[var(--bg-hover)] cursor-pointer"
                >
                  <Download className="h-3.5 w-3.5 text-[var(--text-accent-soft)]" />
                  <span>{isTrash ? t.deleteModal.shTrash : t.deleteModal.shPerm}</span>
                </button>
              </div>
            </div>
          )}
        </div>

        <div className="flex items-center justify-end gap-2.5 border-t border-[var(--border-subtle)] px-6 py-4">
          <button
            type="button"
            onClick={onClose}
            disabled={isDeleting}
            className="h-10 rounded-lg border border-[var(--border-strong)] bg-[var(--bg-btn-secondary)] px-4 text-sm font-medium text-[var(--text-primary)] hover:bg-[var(--bg-btn-secondary-hover)] cursor-pointer"
          >
            {t.deleteModal.cancel}
          </button>

          {canDeleteDirectly ? (
            <button
              type="button"
              onClick={() => onConfirmDirectDelete(deleteMode)}
              disabled={isDeleting}
              className={`inline-flex h-10 items-center gap-2 rounded-lg px-4 text-sm font-semibold text-white transition-colors disabled:opacity-50 cursor-pointer ${
                isTrash
                  ? 'bg-[#5B6EF5] hover:bg-[#7082FA]'
                  : 'border border-[#EF4444] bg-[#B92A36] hover:bg-[#DC2626]'
              }`}
            >
              {isDeleting ? (
                <Loader2 className="h-4 w-4 animate-spin" />
              ) : isTrash ? (
                <Trash className="h-4 w-4" />
              ) : (
                <Trash2 className="h-4 w-4" />
              )}
              <span>
                {isDeleting
                  ? t.deleteModal.processing
                  : isTrash
                  ? t.deleteModal.confirmTrash
                  : t.deleteModal.confirmPermanent}
              </span>
            </button>
          ) : (
            <button
              type="button"
              onClick={onDismissFromListOnly}
              className="inline-flex h-10 items-center gap-2 rounded-lg bg-[#5B6EF5] px-4 text-sm font-semibold text-white hover:bg-[#6E7FF8] cursor-pointer"
            >
              <span>{t.deleteModal.dismissFromList}</span>
            </button>
          )}
        </div>
      </div>
    </div>
  );
};
