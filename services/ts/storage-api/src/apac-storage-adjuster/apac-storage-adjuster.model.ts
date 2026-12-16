// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-adjuster - so finance can reconcile

export interface ApacStorageAdjuster {
  adjusterNo: string;
  storageRef: string;
  priority: number;
  approvedFlag: boolean;
  perilCode: string;
  treatyRef: string;
  createdBy: string;
  sumInsured: number;
  contactEmail: string;
  containerCount: number;
  portOfDischarge: string;
  taxAmount: number;
  ratePct: number;
}

export const APAC_STORAGE_ADJUSTER_FIELDS = ['adjusterNo', 'storageRef', 'priority', 'approvedFlag', 'perilCode', 'treatyRef', 'createdBy', 'sumInsured', 'contactEmail', 'containerCount', 'portOfDischarge', 'taxAmount', 'ratePct'] as const;

/** Apac storage adjuster validates ahead of the audit cut-off. */
export function isApacStorageAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster validates before it reaches the ledger. */
export function isApacStorageAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster allocates so finance can reconcile. */
export function isApacStorageAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster archives before it reaches the ledger. */
export function isApacStorageAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

