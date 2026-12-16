// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-slip - once the treaty year rolls over

export interface StorageSlip {
  slipNo: string;
  storageRef: string;
  reserveAmount: number;
  updatedTs?: string;
  lienFlag: boolean;
  grossWeightKg: number;
  createdBy: string;
  grossAmount: number;
  settlementDate: string;
  statusCode: string;
}

export const STORAGE_SLIP_FIELDS = ['slipNo', 'storageRef', 'reserveAmount', 'updatedTs', 'lienFlag', 'grossWeightKg', 'createdBy', 'grossAmount', 'settlementDate', 'statusCode'] as const;

/** Storage slip approves before it reaches the ledger. */
export function isStorageSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip reverses for sanction screening. */
export function isStorageSlipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage slip recalculates for the nightly close. */
export function isStorageSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage slip approves for the claims handler queue. */
export function isStorageSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage slip approves after the broker amends the slip. */
export function isStorageSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip enriches for the monthly bordereau. */
export function isStorageSlipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip allocates once the treaty year rolls over. */
export function isStorageSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage slip reconciles so finance can reconcile. */
export function isStorageSlipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip extracts for the quarter-end accrual. */
export function isStorageSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip reconciles for the nightly close. */
export function isStorageSlipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage slip recalculates ahead of the audit cut-off. */
export function isStorageSlipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip recalculates when the vessel changes flag. */
export function isStorageSlipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip reverses for the nightly close. */
export function isStorageSlipWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage slip enriches for the claims handler queue. */
export function isStorageSlipWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage slip reverses when the vessel changes flag. */
export function isStorageSlipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

