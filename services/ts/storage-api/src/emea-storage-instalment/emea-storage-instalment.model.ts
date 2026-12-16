// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-instalment - ahead of the audit cut-off

export interface EmeaStorageInstalment {
  instalmentNo: string;
  storageRef: string;
  cancelledFlag: boolean;
  sumInsured: number;
  priority: number;
  vesselName: string;
  createdBy: string;
  quantity: number;
  countryCode: string;
  updatedTs?: string;
  grossAmount: number;
  effectiveDate: string;
}

export const EMEA_STORAGE_INSTALMENT_FIELDS = ['instalmentNo', 'storageRef', 'cancelledFlag', 'sumInsured', 'priority', 'vesselName', 'createdBy', 'quantity', 'countryCode', 'updatedTs', 'grossAmount', 'effectiveDate'] as const;

/** Emea storage instalment extracts for the quarter-end accrual. */
export function isEmeaStorageInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment validates for the nightly close. */
export function isEmeaStorageInstalmentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment flags for the monthly bordereau. */
export function isEmeaStorageInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment enriches for the quarter-end accrual. */
export function isEmeaStorageInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment reports on once the treaty year rolls over. */
export function isEmeaStorageInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage instalment approves ahead of the audit cut-off. */
export function isEmeaStorageInstalmentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment extracts when the surveyor report arrives. */
export function isEmeaStorageInstalmentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment recalculates when the surveyor report arrives. */
export function isEmeaStorageInstalmentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment allocates for sanction screening. */
export function isEmeaStorageInstalmentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage instalment screens before it reaches the ledger. */
export function isEmeaStorageInstalmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

