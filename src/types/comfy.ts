export type TabView = 'unused' | 'used' | 'folders' | 'cpp';

export type DeleteMode = 'trash' | 'permanent';

export type AppTheme = 'auto' | 'dark' | 'light';

export type AppLanguage = 'auto' | 'ru' | 'en';

export type ResolvedTheme = 'dark' | 'light';

export type ResolvedLanguage = 'ru' | 'en';

export type SortField = 'folder' | 'name' | 'size' | 'workflows' | 'format';

export type SortDirection = 'asc' | 'desc';

export type ScanSourceMode = 'server' | 'fs-access' | 'webkit-readonly' | 'sample';

export interface SafeTensorsMeta {
  title?: string;
  architecture?: string;
  description?: string;
  baseModel?: string;
  author?: string;
  tensorCount?: number;
}

export interface ModelItem {
  id: string;
  name: string;
  relPath: string;
  folder: string;
  subPath: string;
  ext: string;
  sizeBytes: number;
  used: boolean;
  usedInWorkflows: string[];
  matchReason?: 'filename' | 'relPath' | 'repoFolder';
  isCacheOrMeta: boolean;
  roleLabel: string;
  precisionHint?: string;
  architectureHint?: string;
  safeTensorsMeta?: SafeTensorsMeta;
}

export interface FolderSummary {
  folder: string;
  totalCount: number;
  usedCount: number;
  unusedCount: number;
  cacheCount: number;
  totalBytes: number;
  usedBytes: number;
  unusedBytes: number;
  cacheBytes: number;
}

export interface ScanResult {
  rootName: string;
  rootPath: string;
  sourceMode: ScanSourceMode;
  canDeleteDirectly: boolean;
  hasModelsDir: boolean;
  hasUserDir: boolean;
  workflowCount: number;
  workflowFiles: string[];
  totalModelsCount: number;
  usedModelsCount: number;
  unusedModelsCount: number;
  totalBytes: number;
  usedBytes: number;
  unusedBytes: number;
  models: ModelItem[];
  folders: FolderSummary[];
  scannedAt: string;
}

export interface HuggingFaceMatch {
  id: string;
  author: string;
  url: string;
  mirrorUrl: string;
  downloads: number;
  likes: number;
  pipelineTag?: string;
  tags: string[];
  lastModified?: string;
}

export interface CivitAiMatch {
  id: number;
  name: string;
  type: string;
  url: string;
  baseModel?: string;
  creator?: string;
}

export interface ModelRemoteInfo {
  queryUsed: string;
  huggingface: HuggingFaceMatch[];
  civitai: CivitAiMatch[];
  directSearchLinks: {
    huggingfaceSearch: string;
    hfMirrorSearch: string;
    civitaiSearch: string;
  };
}

export interface CustomModelNote {
  customHfUrl?: string;
  customMirrorUrl?: string;
  note?: string;
}
