// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-commission - before it reaches the ledger

export interface ApacHullCommission {
  commissionNo: string;
  hullRef: string;
  contactEmail: string;
  containerCount: number;
  updatedTs?: string;
  quantity: number;
  createdBy: string;
  priority: number;
  reserveAmount: number;
  deductibleAmount: number;
  currencyCode: string;
  createdTs?: string;
  cancelledFlag: boolean;
}

export const APAC_HULL_COMMISSION_FIELDS = ['commissionNo', 'hullRef', 'contactEmail', 'containerCount', 'updatedTs', 'quantity', 'createdBy', 'priority', 'reserveAmount', 'deductibleAmount', 'currencyCode', 'createdTs', 'cancelledFlag'] as const;

/** Apac hull commission approves for the monthly bordereau. */
export function isApacHullCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission re-rates for the nightly close. */
export function isApacHullCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull commission reconciles for the monthly bordereau. */
export function isApacHullCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission archives for sanction screening. */
export function isApacHullCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission screens after the broker amends the slip. */
export function isApacHullCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull commission screens before it reaches the ledger. */
export function isApacHullCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission allocates after the broker amends the slip. */
export function isApacHullCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull commission enriches for the quarter-end accrual. */
export function isApacHullCommissionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull commission archives after the broker amends the slip. */
export function isApacHullCommissionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission extracts before it reaches the ledger. */
export function isApacHullCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull commission validates for the claims handler queue. */
export function isApacHullCommissionWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission archives for the nightly close. */
export function isApacHullCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission flags for sanction screening. */
export function isApacHullCommissionWithinAuthority7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull commission reverses for the monthly bordereau. */
export function isApacHullCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

