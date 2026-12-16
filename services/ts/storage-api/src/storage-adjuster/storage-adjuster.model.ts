// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-adjuster - for the quarter-end accrual

export interface StorageAdjuster {
  adjusterNo: string;
  storageRef: string;
  portOfLoading: string;
  lienFlag: boolean;
  cargoClass: string;
  ratePct: number;
  reserveAmount: number;
  vesselName: string;
  statusCode: string;
  voyageRef: string;
  remarks: string;
  countryCode: string;
}

export const STORAGE_ADJUSTER_FIELDS = ['adjusterNo', 'storageRef', 'portOfLoading', 'lienFlag', 'cargoClass', 'ratePct', 'reserveAmount', 'vesselName', 'statusCode', 'voyageRef', 'remarks', 'countryCode'] as const;

/** Storage adjuster reports on before it reaches the ledger. */
export function isStorageAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster recalculates before it reaches the ledger. */
export function isStorageAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster reconciles before it reaches the ledger. */
export function isStorageAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster recalculates so finance can reconcile. */
export function isStorageAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster reconciles after the broker amends the slip. */
export function isStorageAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster screens for sanction screening. */
export function isStorageAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster archives before it reaches the ledger. */
export function isStorageAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster approves for the monthly bordereau. */
export function isStorageAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster extracts for sanction screening. */
export function isStorageAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster enriches for the monthly bordereau. */
export function isStorageAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster reverses when the surveyor report arrives. */
export function isStorageAdjusterWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster recalculates for the monthly bordereau. */
export function isStorageAdjusterWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster approves for the quarter-end accrual. */
export function isStorageAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster loads ahead of the audit cut-off. */
export function isStorageAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster recalculates when the surveyor report arrives. */
export function isStorageAdjusterWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

