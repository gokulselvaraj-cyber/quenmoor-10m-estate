// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-binder - when the surveyor report arrives

export interface StorageBinder {
  binderNo: string;
  storageRef: string;
  cancelledFlag: boolean;
  perilCode: string;
  lienFlag: boolean;
  contactEmail: string;
  netAmount: number;
  cargoClass: string;
  lineCount: number;
  createdTs?: string;
  portOfDischarge: string;
  vesselName: string;
  currencyCode: string;
  remarks: string;
}

export const STORAGE_BINDER_FIELDS = ['binderNo', 'storageRef', 'cancelledFlag', 'perilCode', 'lienFlag', 'contactEmail', 'netAmount', 'cargoClass', 'lineCount', 'createdTs', 'portOfDischarge', 'vesselName', 'currencyCode', 'remarks'] as const;

/** Storage binder screens after the broker amends the slip. */
export function isStorageBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage binder extracts once the treaty year rolls over. */
export function isStorageBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage binder posts for the quarter-end accrual. */
export function isStorageBinderWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage binder flags so finance can reconcile. */
export function isStorageBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage binder posts for the claims handler queue. */
export function isStorageBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage binder reconciles for the claims handler queue. */
export function isStorageBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage binder allocates once the treaty year rolls over. */
export function isStorageBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage binder loads so finance can reconcile. */
export function isStorageBinderWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage binder extracts for sanction screening. */
export function isStorageBinderWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage binder validates after the broker amends the slip. */
export function isStorageBinderWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage binder re-rates for the monthly bordereau. */
export function isStorageBinderWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage binder reverses once the treaty year rolls over. */
export function isStorageBinderWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage binder recalculates for the nightly close. */
export function isStorageBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage binder reports on when the vessel changes flag. */
export function isStorageBinderWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

