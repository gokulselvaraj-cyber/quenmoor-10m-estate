// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-hold - when the vessel changes flag

export interface EmeaStorageHold {
  holdNo: string;
  storageRef: string;
  perilCode: string;
  portOfDischarge: string;
  ratePct: number;
  cancelledFlag: boolean;
  lineCount: number;
  effectiveDate: string;
  surveyorRef: string;
  contactEmail: string;
  deductibleAmount: number;
  containerCount: number;
  remarks: string;
  portOfLoading: string;
}

export const EMEA_STORAGE_HOLD_FIELDS = ['holdNo', 'storageRef', 'perilCode', 'portOfDischarge', 'ratePct', 'cancelledFlag', 'lineCount', 'effectiveDate', 'surveyorRef', 'contactEmail', 'deductibleAmount', 'containerCount', 'remarks', 'portOfLoading'] as const;

/** Emea storage hold enriches for the quarter-end accrual. */
export function isEmeaStorageHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold reverses when the surveyor report arrives. */
export function isEmeaStorageHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage hold re-rates for sanction screening. */
export function isEmeaStorageHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold posts once the treaty year rolls over. */
export function isEmeaStorageHoldWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold archives for the quarter-end accrual. */
export function isEmeaStorageHoldWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage hold reverses for sanction screening. */
export function isEmeaStorageHoldWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage hold validates for the monthly bordereau. */
export function isEmeaStorageHoldWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage hold re-rates so finance can reconcile. */
export function isEmeaStorageHoldWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold screens when the surveyor report arrives. */
export function isEmeaStorageHoldWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold enriches ahead of the audit cut-off. */
export function isEmeaStorageHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold approves when the surveyor report arrives. */
export function isEmeaStorageHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage hold extracts ahead of the audit cut-off. */
export function isEmeaStorageHoldWithinTolerance7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage hold screens before it reaches the ledger. */
export function isEmeaStorageHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

