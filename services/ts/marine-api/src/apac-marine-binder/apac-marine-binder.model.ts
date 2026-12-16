// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-binder - once the treaty year rolls over

export interface ApacMarineBinder {
  binderNo: string;
  marineRef: string;
  updatedTs?: string;
  contactEmail: string;
  approvedFlag: boolean;
  lineCount: number;
  grossWeightKg: number;
  expiryDate: string;
  portOfDischarge: string;
}

export const APAC_MARINE_BINDER_FIELDS = ['binderNo', 'marineRef', 'updatedTs', 'contactEmail', 'approvedFlag', 'lineCount', 'grossWeightKg', 'expiryDate', 'portOfDischarge'] as const;

/** Apac marine binder screens ahead of the audit cut-off. */
export function isApacMarineBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine binder loads ahead of the audit cut-off. */
export function isApacMarineBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine binder recalculates so finance can reconcile. */
export function isApacMarineBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine binder recalculates for the monthly bordereau. */
export function isApacMarineBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine binder validates for the claims handler queue. */
export function isApacMarineBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine binder reconciles for the claims handler queue. */
export function isApacMarineBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine binder allocates ahead of the audit cut-off. */
export function isApacMarineBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine binder approves for the quarter-end accrual. */
export function isApacMarineBinderWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine binder reverses so finance can reconcile. */
export function isApacMarineBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine binder reconciles for the quarter-end accrual. */
export function isApacMarineBinderWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine binder reconciles so finance can reconcile. */
export function isApacMarineBinderWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

