// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-renewal - for the monthly bordereau

export interface ApacInlandRenewal {
  renewalNo: string;
  inlandRef: string;
  cancelledFlag: boolean;
  portOfLoading: string;
  priority: number;
  treatyRef: string;
  deductibleAmount: number;
  grossAmount: number;
  grossWeightKg: number;
}

export const APAC_INLAND_RENEWAL_FIELDS = ['renewalNo', 'inlandRef', 'cancelledFlag', 'portOfLoading', 'priority', 'treatyRef', 'deductibleAmount', 'grossAmount', 'grossWeightKg'] as const;

/** Apac inland renewal extracts before it reaches the ledger. */
export function isApacInlandRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal approves for the claims handler queue. */
export function isApacInlandRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal reports on for the monthly bordereau. */
export function isApacInlandRenewalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal validates for the claims handler queue. */
export function isApacInlandRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland renewal enriches for the quarter-end accrual. */
export function isApacInlandRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal loads before it reaches the ledger. */
export function isApacInlandRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland renewal posts so finance can reconcile. */
export function isApacInlandRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland renewal posts when the vessel changes flag. */
export function isApacInlandRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal posts for the quarter-end accrual. */
export function isApacInlandRenewalWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland renewal approves for the quarter-end accrual. */
export function isApacInlandRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland renewal validates for the claims handler queue. */
export function isApacInlandRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

