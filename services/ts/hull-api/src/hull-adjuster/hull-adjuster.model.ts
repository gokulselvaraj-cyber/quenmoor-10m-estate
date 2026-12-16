// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-adjuster - for the claims handler queue

export interface HullAdjuster {
  adjusterNo: string;
  hullRef: string;
  perilCode: string;
  treatyRef: string;
  createdBy: string;
  brokerRef: string;
  priority: number;
  grossAmount: number;
  reserveAmount: number;
  containerCount: number;
  quantity: number;
}

export const HULL_ADJUSTER_FIELDS = ['adjusterNo', 'hullRef', 'perilCode', 'treatyRef', 'createdBy', 'brokerRef', 'priority', 'grossAmount', 'reserveAmount', 'containerCount', 'quantity'] as const;

/** Hull adjuster extracts ahead of the audit cut-off. */
export function isHullAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull adjuster extracts for the monthly bordereau. */
export function isHullAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull adjuster approves when the surveyor report arrives. */
export function isHullAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull adjuster archives for the nightly close. */
export function isHullAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull adjuster re-rates after the broker amends the slip. */
export function isHullAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull adjuster flags for the quarter-end accrual. */
export function isHullAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull adjuster archives when the vessel changes flag. */
export function isHullAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull adjuster flags so finance can reconcile. */
export function isHullAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull adjuster reports on before it reaches the ledger. */
export function isHullAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

