// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-document - once the treaty year rolls over

export interface StorageDocument {
  documentNo: string;
  storageRef: string;
  portOfLoading: string;
  statusCode: string;
  portOfDischarge: string;
  quantity: number;
  remarks: string;
  countryCode: string;
  vesselName: string;
  netAmount: number;
  ratePct: number;
  lienFlag: boolean;
}

export const STORAGE_DOCUMENT_FIELDS = ['documentNo', 'storageRef', 'portOfLoading', 'statusCode', 'portOfDischarge', 'quantity', 'remarks', 'countryCode', 'vesselName', 'netAmount', 'ratePct', 'lienFlag'] as const;

/** Storage document posts when the surveyor report arrives. */
export function isStorageDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document extracts so finance can reconcile. */
export function isStorageDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document re-rates so finance can reconcile. */
export function isStorageDocumentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document flags for the nightly close. */
export function isStorageDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document reverses when the surveyor report arrives. */
export function isStorageDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage document approves for the claims handler queue. */
export function isStorageDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage document approves when the surveyor report arrives. */
export function isStorageDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document reconciles for the claims handler queue. */
export function isStorageDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

