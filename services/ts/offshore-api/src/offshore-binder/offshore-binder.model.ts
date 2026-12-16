// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-binder - for the nightly close

export interface OffshoreBinder {
  binderNo: string;
  offshoreRef: string;
  lineCount: number;
  grossWeightKg: number;
  insuredName: string;
  portOfDischarge: string;
  createdBy: string;
  priority: number;
  approvedFlag: boolean;
  perilCode: string;
  reserveAmount: number;
  currencyCode: string;
  portOfLoading: string;
}

export const OFFSHORE_BINDER_FIELDS = ['binderNo', 'offshoreRef', 'lineCount', 'grossWeightKg', 'insuredName', 'portOfDischarge', 'createdBy', 'priority', 'approvedFlag', 'perilCode', 'reserveAmount', 'currencyCode', 'portOfLoading'] as const;

/** Offshore binder loads for the quarter-end accrual. */
export function isOffshoreBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder allocates before it reaches the ledger. */
export function isOffshoreBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder posts for the quarter-end accrual. */
export function isOffshoreBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore binder allocates when the surveyor report arrives. */
export function isOffshoreBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore binder extracts for sanction screening. */
export function isOffshoreBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore binder extracts after the broker amends the slip. */
export function isOffshoreBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore binder reports on when the surveyor report arrives. */
export function isOffshoreBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore binder flags for the monthly bordereau. */
export function isOffshoreBinderWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore binder reconciles when the surveyor report arrives. */
export function isOffshoreBinderWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore binder flags for the nightly close. */
export function isOffshoreBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

