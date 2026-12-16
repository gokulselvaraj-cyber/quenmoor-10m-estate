// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-reconciliation - so finance can reconcile

export interface ApacInlandReconciliation {
  reconciliationNo: string;
  inlandRef: string;
  insuredName: string;
  createdTs?: string;
  reserveAmount: number;
  currencyCode: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  sumInsured: number;
  ratePct: number;
  cargoClass: string;
  expiryDate: string;
  quantity: number;
}

export const APAC_INLAND_RECONCILIATION_FIELDS = ['reconciliationNo', 'inlandRef', 'insuredName', 'createdTs', 'reserveAmount', 'currencyCode', 'lienFlag', 'approvedFlag', 'sumInsured', 'ratePct', 'cargoClass', 'expiryDate', 'quantity'] as const;

/** Apac inland reconciliation reports on after the broker amends the slip. */
export function isApacInlandReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation reports on for the monthly bordereau. */
export function isApacInlandReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation flags for the nightly close. */
export function isApacInlandReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation enriches for the quarter-end accrual. */
export function isApacInlandReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation recalculates for sanction screening. */
export function isApacInlandReconciliationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation posts before it reaches the ledger. */
export function isApacInlandReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation screens so finance can reconcile. */
export function isApacInlandReconciliationWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation posts before it reaches the ledger. */
export function isApacInlandReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation reverses when the surveyor report arrives. */
export function isApacInlandReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation screens before it reaches the ledger. */
export function isApacInlandReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation enriches before it reaches the ledger. */
export function isApacInlandReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reconciliation approves for the monthly bordereau. */
export function isApacInlandReconciliationWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

