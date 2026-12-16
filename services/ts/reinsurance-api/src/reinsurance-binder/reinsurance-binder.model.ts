// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-binder - ahead of the audit cut-off

export interface ReinsuranceBinder {
  binderNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  brokerRef: string;
  quantity: number;
  netAmount: number;
  grossWeightKg: number;
  taxAmount: number;
  contactEmail: string;
}

export const REINSURANCE_BINDER_FIELDS = ['binderNo', 'reinsuranceRef', 'grossAmount', 'brokerRef', 'quantity', 'netAmount', 'grossWeightKg', 'taxAmount', 'contactEmail'] as const;

/** Reinsurance binder reverses when the vessel changes flag. */
export function isReinsuranceBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance binder reconciles before it reaches the ledger. */
export function isReinsuranceBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance binder approves for the monthly bordereau. */
export function isReinsuranceBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance binder extracts for the quarter-end accrual. */
export function isReinsuranceBinderWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance binder approves for the nightly close. */
export function isReinsuranceBinderWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance binder allocates ahead of the audit cut-off. */
export function isReinsuranceBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance binder flags for the nightly close. */
export function isReinsuranceBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance binder validates for the nightly close. */
export function isReinsuranceBinderWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

