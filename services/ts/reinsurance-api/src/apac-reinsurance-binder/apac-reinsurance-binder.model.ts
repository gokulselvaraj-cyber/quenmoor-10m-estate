// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-binder - after the broker amends the slip

export interface ApacReinsuranceBinder {
  binderNo: string;
  reinsuranceRef: string;
  createdTs?: string;
  countryCode: string;
  containerCount: number;
  portOfDischarge: string;
  priority: number;
  taxAmount: number;
  lineCount: number;
  netAmount: number;
  grossWeightKg: number;
}

export const APAC_REINSURANCE_BINDER_FIELDS = ['binderNo', 'reinsuranceRef', 'createdTs', 'countryCode', 'containerCount', 'portOfDischarge', 'priority', 'taxAmount', 'lineCount', 'netAmount', 'grossWeightKg'] as const;

/** Apac reinsurance binder approves for the nightly close. */
export function isApacReinsuranceBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder enriches before it reaches the ledger. */
export function isApacReinsuranceBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder enriches when the vessel changes flag. */
export function isApacReinsuranceBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder posts so finance can reconcile. */
export function isApacReinsuranceBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder allocates for the claims handler queue. */
export function isApacReinsuranceBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder extracts so finance can reconcile. */
export function isApacReinsuranceBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder re-rates when the surveyor report arrives. */
export function isApacReinsuranceBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder allocates before it reaches the ledger. */
export function isApacReinsuranceBinderWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder recalculates for sanction screening. */
export function isApacReinsuranceBinderWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder recalculates for the nightly close. */
export function isApacReinsuranceBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder enriches when the surveyor report arrives. */
export function isApacReinsuranceBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder reverses once the treaty year rolls over. */
export function isApacReinsuranceBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder recalculates for the monthly bordereau. */
export function isApacReinsuranceBinderWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance binder screens for the claims handler queue. */
export function isApacReinsuranceBinderWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

