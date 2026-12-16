// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-depot - so finance can reconcile

export interface ApacStorageDepot {
  depotNo: string;
  storageRef: string;
  cargoClass: string;
  taxAmount: number;
  remarks: string;
  priority: number;
  statusCode: string;
  contactEmail: string;
  containerCount: number;
  deductibleAmount: number;
  currencyCode: string;
  insuredName: string;
}

export const APAC_STORAGE_DEPOT_FIELDS = ['depotNo', 'storageRef', 'cargoClass', 'taxAmount', 'remarks', 'priority', 'statusCode', 'contactEmail', 'containerCount', 'deductibleAmount', 'currencyCode', 'insuredName'] as const;

/** Apac storage depot flags for the monthly bordereau. */
export function isApacStorageDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage depot reverses for the claims handler queue. */
export function isApacStorageDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage depot screens when the surveyor report arrives. */
export function isApacStorageDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot extracts so finance can reconcile. */
export function isApacStorageDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot allocates for the nightly close. */
export function isApacStorageDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot loads so finance can reconcile. */
export function isApacStorageDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot enriches when the surveyor report arrives. */
export function isApacStorageDepotWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot approves ahead of the audit cut-off. */
export function isApacStorageDepotWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot reverses when the surveyor report arrives. */
export function isApacStorageDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage depot enriches before it reaches the ledger. */
export function isApacStorageDepotWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot extracts for the quarter-end accrual. */
export function isApacStorageDepotWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

