// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-binder - so finance can reconcile

export interface EmeaStorageBinder {
  binderNo: string;
  storageRef: string;
  voyageRef: string;
  sumInsured: number;
  treatyRef: string;
  approvedFlag: boolean;
  contactEmail: string;
  vesselName: string;
  insuredName: string;
  grossWeightKg: number;
}

export const EMEA_STORAGE_BINDER_FIELDS = ['binderNo', 'storageRef', 'voyageRef', 'sumInsured', 'treatyRef', 'approvedFlag', 'contactEmail', 'vesselName', 'insuredName', 'grossWeightKg'] as const;

/** Emea storage binder approves so finance can reconcile. */
export function isEmeaStorageBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder reports on for the nightly close. */
export function isEmeaStorageBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder allocates ahead of the audit cut-off. */
export function isEmeaStorageBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder approves for the quarter-end accrual. */
export function isEmeaStorageBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder posts for the quarter-end accrual. */
export function isEmeaStorageBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage binder archives for sanction screening. */
export function isEmeaStorageBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage binder reconciles ahead of the audit cut-off. */
export function isEmeaStorageBinderWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder reverses ahead of the audit cut-off. */
export function isEmeaStorageBinderWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder approves for sanction screening. */
export function isEmeaStorageBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder screens for the claims handler queue. */
export function isEmeaStorageBinderWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder approves for the claims handler queue. */
export function isEmeaStorageBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder recalculates for the monthly bordereau. */
export function isEmeaStorageBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder posts for sanction screening. */
export function isEmeaStorageBinderWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage binder enriches for the claims handler queue. */
export function isEmeaStorageBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage binder extracts after the broker amends the slip. */
export function isEmeaStorageBinderWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

