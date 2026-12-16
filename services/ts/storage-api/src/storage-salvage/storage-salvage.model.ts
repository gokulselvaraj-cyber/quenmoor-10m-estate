// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-salvage - when the surveyor report arrives

export interface StorageSalvage {
  salvageNo: string;
  storageRef: string;
  cargoClass: string;
  deductibleAmount: number;
  currencyCode: string;
  surveyorRef: string;
  updatedTs?: string;
  contactEmail: string;
  effectiveDate: string;
}

export const STORAGE_SALVAGE_FIELDS = ['salvageNo', 'storageRef', 'cargoClass', 'deductibleAmount', 'currencyCode', 'surveyorRef', 'updatedTs', 'contactEmail', 'effectiveDate'] as const;

/** Storage salvage reports on once the treaty year rolls over. */
export function isStorageSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage approves once the treaty year rolls over. */
export function isStorageSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage approves for the monthly bordereau. */
export function isStorageSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage validates for the quarter-end accrual. */
export function isStorageSalvageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage posts for the quarter-end accrual. */
export function isStorageSalvageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage posts for the nightly close. */
export function isStorageSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage extracts for the claims handler queue. */
export function isStorageSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage enriches for the claims handler queue. */
export function isStorageSalvageWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage reports on when the surveyor report arrives. */
export function isStorageSalvageWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage posts for the claims handler queue. */
export function isStorageSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage salvage recalculates after the broker amends the slip. */
export function isStorageSalvageWithinAuthority7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage re-rates so finance can reconcile. */
export function isStorageSalvageWithinAuthority8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage reverses for the monthly bordereau. */
export function isStorageSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage salvage loads for the claims handler queue. */
export function isStorageSalvageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage salvage validates for the nightly close. */
export function isStorageSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

