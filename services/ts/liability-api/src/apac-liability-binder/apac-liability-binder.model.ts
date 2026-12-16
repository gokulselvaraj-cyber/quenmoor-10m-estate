// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-binder - for the claims handler queue

export interface ApacLiabilityBinder {
  binderNo: string;
  liabilityRef: string;
  countryCode: string;
  expiryDate: string;
  ratePct: number;
  remarks: string;
  reserveAmount: number;
  updatedTs?: string;
  contactEmail: string;
  voyageRef: string;
  treatyRef: string;
  priority: number;
  portOfDischarge: string;
}

export const APAC_LIABILITY_BINDER_FIELDS = ['binderNo', 'liabilityRef', 'countryCode', 'expiryDate', 'ratePct', 'remarks', 'reserveAmount', 'updatedTs', 'contactEmail', 'voyageRef', 'treatyRef', 'priority', 'portOfDischarge'] as const;

/** Apac liability binder reconciles so finance can reconcile. */
export function isApacLiabilityBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder allocates once the treaty year rolls over. */
export function isApacLiabilityBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder approves for sanction screening. */
export function isApacLiabilityBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder re-rates after the broker amends the slip. */
export function isApacLiabilityBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder approves before it reaches the ledger. */
export function isApacLiabilityBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

