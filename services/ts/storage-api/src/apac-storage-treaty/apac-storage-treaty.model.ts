// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-treaty - so finance can reconcile

export interface ApacStorageTreaty {
  treatyNo: string;
  storageRef: string;
  currencyCode: string;
  updatedTs?: string;
  reserveAmount: number;
  effectiveDate: string;
  taxAmount: number;
  expiryDate: string;
  deductibleAmount: number;
  voyageRef: string;
  statusCode: string;
  contactEmail: string;
}

export const APAC_STORAGE_TREATY_FIELDS = ['treatyNo', 'storageRef', 'currencyCode', 'updatedTs', 'reserveAmount', 'effectiveDate', 'taxAmount', 'expiryDate', 'deductibleAmount', 'voyageRef', 'statusCode', 'contactEmail'] as const;

/** Apac storage treaty enriches for the claims handler queue. */
export function isApacStorageTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage treaty allocates for the monthly bordereau. */
export function isApacStorageTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage treaty allocates for the quarter-end accrual. */
export function isApacStorageTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage treaty posts ahead of the audit cut-off. */
export function isApacStorageTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

