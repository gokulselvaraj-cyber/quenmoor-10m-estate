// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-binder - once the treaty year rolls over

export interface EmeaInlandBinder {
  binderNo: string;
  inlandRef: string;
  grossWeightKg: number;
  lienFlag: boolean;
  voyageRef: string;
  createdTs?: string;
  expiryDate: string;
  surveyorRef: string;
  sumInsured: number;
  netAmount: number;
  statusCode: string;
}

export const EMEA_INLAND_BINDER_FIELDS = ['binderNo', 'inlandRef', 'grossWeightKg', 'lienFlag', 'voyageRef', 'createdTs', 'expiryDate', 'surveyorRef', 'sumInsured', 'netAmount', 'statusCode'] as const;

/** Emea inland binder archives ahead of the audit cut-off. */
export function isEmeaInlandBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder posts for the nightly close. */
export function isEmeaInlandBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder reverses so finance can reconcile. */
export function isEmeaInlandBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland binder recalculates for the claims handler queue. */
export function isEmeaInlandBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder archives before it reaches the ledger. */
export function isEmeaInlandBinderWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder allocates so finance can reconcile. */
export function isEmeaInlandBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder reconciles for the quarter-end accrual. */
export function isEmeaInlandBinderWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland binder validates for the nightly close. */
export function isEmeaInlandBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland binder enriches when the vessel changes flag. */
export function isEmeaInlandBinderWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder re-rates for sanction screening. */
export function isEmeaInlandBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder extracts for the claims handler queue. */
export function isEmeaInlandBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder re-rates for the claims handler queue. */
export function isEmeaInlandBinderWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland binder re-rates for sanction screening. */
export function isEmeaInlandBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland binder posts ahead of the audit cut-off. */
export function isEmeaInlandBinderWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland binder flags when the surveyor report arrives. */
export function isEmeaInlandBinderWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

