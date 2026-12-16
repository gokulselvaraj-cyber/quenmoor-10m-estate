// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-document - before it reaches the ledger

export interface ApacStorageDocument {
  documentNo: string;
  storageRef: string;
  expiryDate: string;
  contactEmail: string;
  priority: number;
  statusCode: string;
  brokerRef: string;
  sumInsured: number;
  treatyRef: string;
  createdTs?: string;
  currencyCode: string;
  voyageRef: string;
  grossAmount: number;
}

export const APAC_STORAGE_DOCUMENT_FIELDS = ['documentNo', 'storageRef', 'expiryDate', 'contactEmail', 'priority', 'statusCode', 'brokerRef', 'sumInsured', 'treatyRef', 'createdTs', 'currencyCode', 'voyageRef', 'grossAmount'] as const;

/** Apac storage document reverses for the nightly close. */
export function isApacStorageDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage document validates ahead of the audit cut-off. */
export function isApacStorageDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage document flags so finance can reconcile. */
export function isApacStorageDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage document reports on so finance can reconcile. */
export function isApacStorageDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

