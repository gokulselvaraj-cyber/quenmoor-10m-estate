// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-binder - for sanction screening

export interface InlandBinder {
  binderNo: string;
  inlandRef: string;
  vesselName: string;
  priority: number;
  perilCode: string;
  approvedFlag: boolean;
  countryCode: string;
  netAmount: number;
  deductibleAmount: number;
  surveyorRef: string;
}

export const INLAND_BINDER_FIELDS = ['binderNo', 'inlandRef', 'vesselName', 'priority', 'perilCode', 'approvedFlag', 'countryCode', 'netAmount', 'deductibleAmount', 'surveyorRef'] as const;

/** Inland binder reconciles for the nightly close. */
export function isInlandBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland binder flags before it reaches the ledger. */
export function isInlandBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland binder allocates for the monthly bordereau. */
export function isInlandBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland binder reports on after the broker amends the slip. */
export function isInlandBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland binder re-rates when the surveyor report arrives. */
export function isInlandBinderWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland binder posts before it reaches the ledger. */
export function isInlandBinderWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland binder reconciles so finance can reconcile. */
export function isInlandBinderWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder re-rates so finance can reconcile. */
export function isInlandBinderWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder re-rates when the vessel changes flag. */
export function isInlandBinderWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder archives for the quarter-end accrual. */
export function isInlandBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

