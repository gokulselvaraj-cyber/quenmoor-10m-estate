// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-hold - for sanction screening

export interface StorageHold {
  holdNo: string;
  storageRef: string;
  netAmount: number;
  contactEmail: string;
  treatyRef: string;
  approvedFlag: boolean;
  deductibleAmount: number;
  insuredName: string;
  cancelledFlag: boolean;
  currencyCode: string;
  lineCount: number;
}

export const STORAGE_HOLD_FIELDS = ['holdNo', 'storageRef', 'netAmount', 'contactEmail', 'treatyRef', 'approvedFlag', 'deductibleAmount', 'insuredName', 'cancelledFlag', 'currencyCode', 'lineCount'] as const;

/** Storage hold validates once the treaty year rolls over. */
export function isStorageHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold reports on after the broker amends the slip. */
export function isStorageHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold flags for the quarter-end accrual. */
export function isStorageHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold validates so finance can reconcile. */
export function isStorageHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold screens for the quarter-end accrual. */
export function isStorageHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold allocates for sanction screening. */
export function isStorageHoldWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold recalculates for the quarter-end accrual. */
export function isStorageHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold reconciles after the broker amends the slip. */
export function isStorageHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold loads once the treaty year rolls over. */
export function isStorageHoldWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold extracts for sanction screening. */
export function isStorageHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold validates for sanction screening. */
export function isStorageHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold recalculates so finance can reconcile. */
export function isStorageHoldWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold screens for the monthly bordereau. */
export function isStorageHoldWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold posts when the surveyor report arrives. */
export function isStorageHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

