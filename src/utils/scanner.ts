import type {
  DeleteMode,
  FolderSummary,
  ModelItem,
  SafeTensorsMeta,
  ScanResult,
  ScanSourceMode,
} from '../types/comfy';

export interface BrowserFileEntry {
  relFromComfy: string;
  name: string;
  size: number;
  getFile: () => Promise<File>;
  deleteEntry?: () => Promise<void>;
}

const SKIP_DIRS_WHEN_NO_USER = new Set([
  'models',
  'custom_nodes',
  'output',
  'input',
  'temp',
  '.git',
  '__pycache__',
]);

const CACHE_EXT_OR_NAMES = new Set([
  '.gitignore',
  '.gitattributes',
  '.ds_store',
  'thumbs.db',
]);

export function normalizeSlashes(input: string): string {
  return input.replace(/\\/g, '/');
}

export function formatBytes(bytes: number): string {
  if (!Number.isFinite(bytes) || bytes <= 0) return '0 B';
  const units = ['B', 'KB', 'MB', 'GB', 'TB'];
  let val = bytes;
  let idx = 0;
  while (val >= 1024 && idx < units.length - 1) {
    val /= 1024;
    idx += 1;
  }
  return `${val.toFixed(idx === 0 ? 0 : 2)} ${units[idx]}`;
}

export function formatNumber(num: number): string {
  return new Intl.NumberFormat('ru-RU').format(num);
}

export function isIgnoredPlaceholderFile(filename: string): boolean {
  const lower = filename.toLowerCase();
  return (
    lower.startsWith('put_') ||
    lower === 'readme.md' ||
    lower === 'readme.txt' ||
    lower === '.gitkeep' ||
    lower === '.placeholder'
  );
}

export function isCacheOrMetadataFile(relPath: string, filename: string): boolean {
  const lowerRel = `/${normalizeSlashes(relPath).toLowerCase()}`;
  const lowerName = filename.toLowerCase();
  if (lowerRel.includes('/.cache/') || lowerRel.includes('.huggingface')) {
    return true;
  }
  if (
    lowerName.endsWith('.metadata') ||
    lowerName.endsWith('.lock') ||
    lowerName.endsWith('.tmp') ||
    lowerName === '.validation_cache.json' ||
    CACHE_EXT_OR_NAMES.has(lowerName)
  ) {
    return true;
  }
  return false;
}

export function classifyFolderRole(folder: string, filename: string): string {
  const f = folder.toLowerCase();
  const n = filename.toLowerCase();
  if (f === 'checkpoints') return 'Checkpoint';
  if (f === 'diffusion_models' || f === 'unet') return 'Diffusion Model';
  if (f === 'loras') return 'LoRA';
  if (f === 'vae' || f === 'vae_approx') return 'VAE';
  if (f === 'controlnet' || f === 't2i_adapter') return 'ControlNet';
  if (f === 'clip' || f === 'text_encoders' || f === 'clip_vision') return 'Text / Vision Encoder';
  if (f === 'llm' || f === 'vlm') return 'LLM / VLM';
  if (f === 'upscale_models') return 'Upscaler';
  if (f === 'embeddings') return 'Embedding';
  if (f === 'ipadapter' || f === 'pulid' || f === 'instantid') return 'Adapter';
  if (f === 'insightface' || f === 'facerestore_models' || f === 'facedetection') return 'Face Model';
  if (f === 'style_models') return 'Style Model';
  if (f === 'audio_encoders' || f === 'sams') return 'Audio / Segment';
  if (n.endsWith('.gguf')) return 'Quantized GGUF';
  return 'Model Asset';
}

export function detectPrecisionAndArch(filename: string, folder: string): {
  precisionHint?: string;
  architectureHint?: string;
} {
  const lower = filename.toLowerCase();
  let precisionHint: string | undefined;
  if (lower.includes('fp8_e4m3fn') || lower.includes('e4m3fn')) precisionHint = 'FP8 E4M3';
  else if (lower.includes('fp8')) precisionHint = 'FP8';
  else if (lower.includes('bf16')) precisionHint = 'BF16';
  else if (lower.includes('fp16') || lower.includes('f16')) precisionHint = 'FP16';
  else if (lower.includes('fp32')) precisionHint = 'FP32';
  else {
    const ggufMatch = lower.match(/q[2-8]_[0km](?:_[sml])?/i);
    if (ggufMatch) precisionHint = ggufMatch[0].toUpperCase();
  }

  let architectureHint: string | undefined;
  if (lower.includes('flux')) architectureHint = 'FLUX';
  else if (lower.includes('wan2') || lower.includes('wan_2') || lower.includes('wan-2')) architectureHint = 'Wan 2.1 / 2.2';
  else if (lower.includes('hunyuan')) architectureHint = 'HunyuanVideo';
  else if (lower.includes('qwen')) architectureHint = 'Qwen';
  else if (lower.includes('florence')) architectureHint = 'Florence-2';
  else if (lower.includes('sdxl') || lower.includes('xl_')) architectureHint = 'SDXL';
  else if (lower.includes('sd3')) architectureHint = 'SD 3.x';
  else if (lower.includes('sd15') || lower.includes('v1-5')) architectureHint = 'SD 1.5';
  else if (lower.includes('ltx')) architectureHint = 'LTX-Video';
  else if (lower.includes('cogvideo')) architectureHint = 'CogVideoX';
  else if (lower.includes('chroma')) architectureHint = 'Chroma';
  else if (lower.includes('hidream')) architectureHint = 'HiDream';
  else if (lower.includes('t5xxl') || lower.includes('umt5')) architectureHint = 'T5 Text Encoder';
  else if (folder.toLowerCase() === 'upscale_models') architectureHint = 'Super-Resolution';

  return { precisionHint, architectureHint };
}

export async function readBrowserSafeTensorsHeader(file: File): Promise<SafeTensorsMeta | undefined> {
  try {
    if (file.size < 16) return undefined;
    const lenBuf = await file.slice(0, 8).arrayBuffer();
    const view = new DataView(lenBuf);
    const headerLenBig = view.getBigUint64(0, true);
    if (headerLenBig <= 0n || headerLenBig > 2_000_000n) return undefined;

    const headerLen = Number(headerLenBig);
    if (headerLen > 256_000) return undefined;

    const text = await file.slice(8, 8 + headerLen).text();
    const parsed = JSON.parse(text) as Record<string, unknown>;
    const meta = (parsed.__metadata__ || {}) as Record<string, unknown>;
    const tensorCount = Object.keys(parsed).filter((k) => k !== '__metadata__').length;

    const result: SafeTensorsMeta = { tensorCount };
    if (typeof meta['modelspec.title'] === 'string') result.title = meta['modelspec.title'];
    else if (typeof meta['ss_output_name'] === 'string') result.title = meta['ss_output_name'];
    if (typeof meta['modelspec.architecture'] === 'string') result.architecture = meta['modelspec.architecture'];
    if (typeof meta['modelspec.description'] === 'string') result.description = meta['modelspec.description'];
    if (typeof meta['ss_base_model_version'] === 'string') result.baseModel = meta['ss_base_model_version'];
    if (typeof meta['modelspec.author'] === 'string') result.author = meta['modelspec.author'];
    return result;
  } catch {
    return undefined;
  }
}

export function extractStringsFromJsonContent(raw: string): string[] {
  const out: string[] = [];
  try {
    const parsed: unknown = JSON.parse(raw);
    const stack: unknown[] = [parsed];
    while (stack.length > 0) {
      const cur = stack.pop();
      if (typeof cur === 'string') {
        if (cur.length > 0 && cur.length < 1000) {
          out.push(normalizeSlashes(cur).toLowerCase());
        }
      } else if (Array.isArray(cur)) {
        for (let i = 0; i < cur.length; i++) stack.push(cur[i]);
      } else if (cur && typeof cur === 'object') {
        const vals = Object.values(cur as Record<string, unknown>);
        for (let i = 0; i < vals.length; i++) stack.push(vals[i]);
      }
    }
    return out;
  } catch {
    const regex = /"((?:\\.|[^"\\])*)"/g;
    let match: RegExpExecArray | null;
    while ((match = regex.exec(raw)) !== null) {
      if (match[1] && match[1].length < 1000) {
        out.push(normalizeSlashes(match[1]).toLowerCase());
      }
    }
    return out;
  }
}

export function buildFolderSummaries(models: ModelItem[]): FolderSummary[] {
  const map = new Map<string, FolderSummary>();
  for (const m of models) {
    let f = map.get(m.folder);
    if (!f) {
      f = {
        folder: m.folder,
        totalCount: 0,
        usedCount: 0,
        unusedCount: 0,
        cacheCount: 0,
        totalBytes: 0,
        usedBytes: 0,
        unusedBytes: 0,
        cacheBytes: 0,
      };
      map.set(m.folder, f);
    }
    f.totalCount += 1;
    f.totalBytes += m.sizeBytes;
    if (m.isCacheOrMeta) {
      f.cacheCount += 1;
      f.cacheBytes += m.sizeBytes;
    }
    if (m.used) {
      f.usedCount += 1;
      f.usedBytes += m.sizeBytes;
    } else {
      f.unusedCount += 1;
      f.unusedBytes += m.sizeBytes;
    }
  }
  return Array.from(map.values()).sort((a, b) => b.totalBytes - a.totalBytes);
}

export interface BrowserScanOutput {
  scanResult: ScanResult;
  deleteCallbacks: Map<string, () => Promise<void>>;
}

export async function processBrowserEntries(
  rootName: string,
  entries: BrowserFileEntry[],
  sourceMode: ScanSourceMode,
  canDeleteDirectly: boolean,
  onProgress?: (msg: string) => void
): Promise<BrowserScanOutput> {
  const hasModelsDir = entries.some((e) => e.relFromComfy.toLowerCase().startsWith('models/'));
  const hasUserDir = entries.some((e) => e.relFromComfy.toLowerCase().startsWith('user/'));

  const workflowEntries = entries.filter((e) => {
    const lower = e.relFromComfy.toLowerCase();
    const fname = e.name.toLowerCase();
    if (!lower.endsWith('.json')) return false;
    if (fname === 'object_info.json' || fname === 'comfy.settings.json') return false;
    if (
      lower.includes('/__agent/') ||
      lower.includes('/.widget-catalog/') ||
      lower.includes('/scratch/')
    ) {
      return false;
    }
    if (hasUserDir) return lower.startsWith('user/');
    const firstSeg = lower.split('/')[0];
    return !SKIP_DIRS_WHEN_NO_USER.has(firstSeg);
  });

  onProgress?.(`Чтение ${workflowEntries.length} JSON воркфлоу...`);

  const workflowTokens: Array<{ wfName: string; tokens: string[] }> = [];
  for (const wf of workflowEntries) {
    try {
      const file = await wf.getFile();
      const text = await file.text();
      workflowTokens.push({
        wfName: wf.relFromComfy,
        tokens: extractStringsFromJsonContent(text),
      });
    } catch {
      // skip unreadable file
    }
  }

  const modelEntries = entries.filter(
    (e) => e.relFromComfy.toLowerCase().startsWith('models/') && !isIgnoredPlaceholderFile(e.name)
  );
  onProgress?.(`Анализ ${modelEntries.length} файлов в models...`);

  const models: ModelItem[] = [];
  const deleteCallbacks = new Map<string, () => Promise<void>>();

  for (let i = 0; i < modelEntries.length; i++) {
    const entry = modelEntries[i];
    const relPath = entry.relFromComfy.slice('models/'.length);
    const slashIdx = relPath.indexOf('/');
    const folder = slashIdx >= 0 ? relPath.slice(0, slashIdx) : 'root';
    const subPath = slashIdx >= 0 ? relPath.slice(slashIdx + 1) : relPath;
    const dotIdx = entry.name.lastIndexOf('.');
    const ext = dotIdx >= 0 ? entry.name.slice(dotIdx).toLowerCase() : '(нет)';

    const isCache = isCacheOrMetadataFile(relPath, entry.name);
    const fileLower = entry.name.toLowerCase();
    const relLower = relPath.toLowerCase();
    const subParts = subPath.split('/').filter(Boolean);
    const parentRepoLower = subParts.length >= 2 && !isCache ? subParts[0].toLowerCase() : '';

    const matchedWorkflows: string[] = [];
    let matchReason: ModelItem['matchReason'];

    if (!isCache) {
      for (const wf of workflowTokens) {
        let matched = false;
        for (const tok of wf.tokens) {
          if (!tok) continue;
          if (tok === fileLower || tok === relLower || tok.includes(relLower)) {
            matched = true;
            matchReason = tok === relLower || tok.includes(relLower) ? 'relPath' : 'filename';
            break;
          }
          if (fileLower.length > 5 && tok.includes(fileLower)) {
            matched = true;
            matchReason = 'filename';
            break;
          }
          if (parentRepoLower && parentRepoLower.length > 3 && tok.includes(parentRepoLower)) {
            matched = true;
            matchReason = 'repoFolder';
            break;
          }
        }
        if (matched) matchedWorkflows.push(wf.wfName);
      }
    }

    let safeTensorsMeta: SafeTensorsMeta | undefined;
    if (ext === '.safetensors' && !isCache) {
      try {
        const file = await entry.getFile();
        safeTensorsMeta = await readBrowserSafeTensorsHeader(file);
      } catch {
        safeTensorsMeta = undefined;
      }
    }

    const { precisionHint, architectureHint } = detectPrecisionAndArch(entry.name, folder);

    if (entry.deleteEntry) {
      deleteCallbacks.set(relPath, entry.deleteEntry);
    }

    models.push({
      id: relPath,
      name: entry.name,
      relPath,
      folder,
      subPath,
      ext,
      sizeBytes: entry.size,
      used: matchedWorkflows.length > 0,
      usedInWorkflows: matchedWorkflows,
      matchReason,
      isCacheOrMeta: isCache,
      roleLabel: isCache ? 'Кэш / Метаданные' : classifyFolderRole(folder, entry.name),
      precisionHint,
      architectureHint,
      safeTensorsMeta,
    });
  }

  const usedModels = models.filter((x) => x.used);
  const unusedModels = models.filter((x) => !x.used);

  const scanResult: ScanResult = {
    rootName,
    rootPath: rootName,
    sourceMode,
    canDeleteDirectly,
    hasModelsDir,
    hasUserDir,
    workflowCount: workflowEntries.length,
    workflowFiles: workflowEntries.map((w) => w.relFromComfy),
    totalModelsCount: models.length,
    usedModelsCount: usedModels.length,
    unusedModelsCount: unusedModels.length,
    totalBytes: models.reduce((a, b) => a + b.sizeBytes, 0),
    usedBytes: usedModels.reduce((a, b) => a + b.sizeBytes, 0),
    unusedBytes: unusedModels.reduce((a, b) => a + b.sizeBytes, 0),
    models,
    folders: buildFolderSummaries(models),
    scannedAt: new Date().toISOString(),
  };

  return { scanResult, deleteCallbacks };
}

export async function collectEntriesFromDirectoryHandle(
  rootHandle: FileSystemDirectoryHandle,
  onProgress?: (msg: string) => void
): Promise<BrowserFileEntry[]> {
  const entries: BrowserFileEntry[] = [];

  async function walk(dirHandle: FileSystemDirectoryHandle, prefix: string) {
    for await (const [name, handle] of dirHandle.entries()) {
      const rel = prefix ? `${prefix}/${name}` : name;
      if (handle.kind === 'directory') {
        const lowerTop = rel.split('/')[0].toLowerCase();
        if (
          lowerTop === 'output' ||
          lowerTop === 'temp' ||
          lowerTop === '.git' ||
          lowerTop === '__pycache__' ||
          lowerTop === 'custom_nodes'
        ) {
          continue;
        }
        await walk(handle as FileSystemDirectoryHandle, rel);
      } else if (handle.kind === 'file') {
        const fileHandle = handle as FileSystemFileHandle;
        const relLower = rel.toLowerCase();
        if (!relLower.startsWith('models/') && !relLower.endsWith('.json')) {
          continue;
        }
        const fileObj = await fileHandle.getFile();
        entries.push({
          relFromComfy: rel,
          name,
          size: fileObj.size,
          getFile: () => fileHandle.getFile(),
          deleteEntry: async () => {
            await dirHandle.removeEntry(name);
          },
        });
        if (entries.length % 50 === 0) {
          onProgress?.(`Найдено файлов: ${entries.length}...`);
        }
      }
    }
  }

  await walk(rootHandle, '');
  return entries;
}

export function collectEntriesFromFileList(files: FileList): {
  rootName: string;
  entries: BrowserFileEntry[];
} {
  const list = Array.from(files);
  let rootName = 'ComfyUI';
  if (list.length > 0 && list[0].webkitRelativePath) {
    rootName = list[0].webkitRelativePath.split('/')[0] || 'ComfyUI';
  }

  const entries: BrowserFileEntry[] = [];
  for (const file of list) {
    const relFull = normalizeSlashes(file.webkitRelativePath || file.name);
    const slashIdx = relFull.indexOf('/');
    const relFromComfy = slashIdx >= 0 ? relFull.slice(slashIdx + 1) : relFull;
    const relLower = relFromComfy.toLowerCase();
    if (!relLower.startsWith('models/') && !relLower.endsWith('.json')) {
      continue;
    }
    entries.push({
      relFromComfy,
      name: file.name,
      size: file.size,
      getFile: async () => file,
    });
  }

  return { rootName, entries };
}

export async function collectEntriesFromDataTransfer(
  items: DataTransferItemList
): Promise<{ rootName: string; entries: BrowserFileEntry[] } | null> {
  const firstItem = items[0];
  if (!firstItem || typeof firstItem.webkitGetAsEntry !== 'function') return null;
  const rootEntry = firstItem.webkitGetAsEntry();
  if (!rootEntry || !rootEntry.isDirectory) return null;

  const dirEntry = rootEntry as FileSystemDirectoryEntry;
  const entries: BrowserFileEntry[] = [];

  async function readAllEntries(reader: FileSystemDirectoryReader): Promise<FileSystemEntry[]> {
    const batch: FileSystemEntry[] = [];
    while (true) {
      const chunk = await new Promise<FileSystemEntry[]>((resolve, reject) => {
        reader.readEntries(resolve, reject);
      });
      if (chunk.length === 0) break;
      batch.push(...chunk);
    }
    return batch;
  }

  async function walk(entry: FileSystemDirectoryEntry, prefix: string) {
    const children = await readAllEntries(entry.createReader());
    for (const child of children) {
      const rel = prefix ? `${prefix}/${child.name}` : child.name;
      if (child.isDirectory) {
        const lowerTop = rel.split('/')[0].toLowerCase();
        if (
          lowerTop === 'output' ||
          lowerTop === 'temp' ||
          lowerTop === '.git' ||
          lowerTop === '__pycache__' ||
          lowerTop === 'custom_nodes'
        ) {
          continue;
        }
        await walk(child as FileSystemDirectoryEntry, rel);
      } else if (child.isFile) {
        const relLower = rel.toLowerCase();
        if (!relLower.startsWith('models/') && !relLower.endsWith('.json')) {
          continue;
        }
        const fileEntry = child as FileSystemFileEntry;
        const file = await new Promise<File>((resolve, reject) => {
          fileEntry.file(resolve, reject);
        });
        entries.push({
          relFromComfy: rel,
          name: child.name,
          size: file.size,
          getFile: async () => file,
        });
      }
    }
  }

  await walk(dirEntry, '');
  return { rootName: dirEntry.name, entries };
}

export function generateCleanupScript(
  rootPath: string,
  relPaths: string[],
  platform: 'powershell' | 'bash',
  mode: DeleteMode = 'trash'
): string {
  const cleanRoot = rootPath.replace(/[/\\]+$/, '');
  if (platform === 'powershell') {
    const lines = [
      `# ComfyCleaner — ${mode === 'trash' ? 'перемещение в Корзину Windows' : 'безвозвратное удаление неиспользуемых моделей ComfyUI'}`,
      `$ComfyRoot = "${cleanRoot.includes('\\') || cleanRoot.includes(':') ? cleanRoot : `C:\\Path\\To\\${cleanRoot}`}"`,
      '$FilesToRemove = @(',
      ...relPaths.map((p) => `  "models\\${p.replace(/\//g, '\\')}"`),
      ')',
    ];

    if (mode === 'trash') {
      lines.push(
        'Add-Type -AssemblyName Microsoft.VisualBasic',
        'foreach ($rel in $FilesToRemove) {',
        '  $full = Join-Path $ComfyRoot $rel',
        '  if (Test-Path -LiteralPath $full) {',
        '    [Microsoft.VisualBasic.FileIO.FileSystem]::DeleteFile($full, "OnlyErrorDialogs", "SendToRecycleBin")',
        '    Write-Host "Moved to Recycle Bin: $rel"',
        '  }',
        '}'
      );
    } else {
      lines.push(
        'foreach ($rel in $FilesToRemove) {',
        '  $full = Join-Path $ComfyRoot $rel',
        '  if (Test-Path -LiteralPath $full) {',
        '    Remove-Item -LiteralPath $full -Force',
        '    Write-Host "Deleted permanently: $rel"',
        '  }',
        '}'
      );
    }
    return lines.join('\n');
  }

  const lines = [
    '#!/usr/bin/env bash',
    `# ComfyCleaner — ${mode === 'trash' ? 'перемещение в резервную корзину .comfy_trash' : 'безвозвратное удаление неиспользуемых моделей ComfyUI'}`,
    `COMFY_ROOT="${cleanRoot.startsWith('/') ? cleanRoot : `./${cleanRoot}`}"`,
    'FILES=(',
    ...relPaths.map((p) => `  "models/${p}"`),
    ')',
  ];

  if (mode === 'trash') {
    lines.push(
      'TRASH_DIR="$COMFY_ROOT/.comfy_trash/$(date +%Y%m%d_%H%M%S)"',
      'for rel in "${FILES[@]}"; do',
      '  target="$COMFY_ROOT/$rel"',
      '  if [ -f "$target" ]; then',
      '    mkdir -p "$TRASH_DIR/$(dirname "$rel")"',
      '    mv "$target" "$TRASH_DIR/$rel"',
      '    echo "Moved to $TRASH_DIR: $rel"',
      '  fi',
      'done'
    );
  } else {
    lines.push(
      'for rel in "${FILES[@]}"; do',
      '  target="$COMFY_ROOT/$rel"',
      '  if [ -f "$target" ]; then',
      '    rm -f "$target"',
      '    echo "Deleted permanently: $rel"',
      '  fi',
      'done'
    );
  }
  return lines.join('\n');
}
