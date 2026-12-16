// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-warranty - before it reaches the ledger

export interface EmeaStorageWarranty {
  warrantyNo: string;
  storageRef: string;
  countryCode: string;
  currencyCode: string;
  createdBy: string;
  insuredName: string;
  sumInsured: number;
  grossWeightKg: number;
  lineCount: number;
  grossAmount: number;
  statusCode: string;
  portOfDischarge: string;
  quantity: number;
  approvedFlag: boolean;
}

export const EMEA_STORAGE_WARRANTY_FIELDS = ['warrantyNo', 'storageRef', 'countryCode', 'currencyCode', 'createdBy', 'insuredName', 'sumInsured', 'grossWeightKg', 'lineCount', 'grossAmount', 'statusCode', 'portOfDischarge', 'quantity', 'approvedFlag'] as const;

/** Emea storage warranty approves for the quarter-end accrual. */
export function isEmeaStorageWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reconciles for sanction screening. */
export function isEmeaStorageWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty validates for sanction screening. */
export function isEmeaStorageWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage warranty screens ahead of the audit cut-off. */
export function isEmeaStorageWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty flags once the treaty year rolls over. */
export function isEmeaStorageWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reports on so finance can reconcile. */
export function isEmeaStorageWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty approves for the quarter-end accrual. */
export function isEmeaStorageWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage warranty enriches once the treaty year rolls over. */
export function isEmeaStorageWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reports on for the monthly bordereau. */
export function isEmeaStorageWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty recalculates for the nightly close. */
export function isEmeaStorageWarrantyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty allocates when the vessel changes flag. */
export function isEmeaStorageWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage warranty archives for the monthly bordereau. */
export function isEmeaStorageWarrantyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty re-rates ahead of the audit cut-off. */
export function isEmeaStorageWarrantyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

