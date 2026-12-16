// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-reserve - so finance can reconcile

export interface ApacHullReserve {
  reserveNo: string;
  hullRef: string;
  updatedTs?: string;
  grossWeightKg: number;
  grossAmount: number;
  sumInsured: number;
  reserveAmount: number;
  cancelledFlag: boolean;
  effectiveDate: string;
}

export const APAC_HULL_RESERVE_FIELDS = ['reserveNo', 'hullRef', 'updatedTs', 'grossWeightKg', 'grossAmount', 'sumInsured', 'reserveAmount', 'cancelledFlag', 'effectiveDate'] as const;

/** Apac hull reserve re-rates for the quarter-end accrual. */
export function isApacHullReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reserve loads so finance can reconcile. */
export function isApacHullReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reserve recalculates for the quarter-end accrual. */
export function isApacHullReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reserve recalculates before it reaches the ledger. */
export function isApacHullReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull reserve extracts so finance can reconcile. */
export function isApacHullReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull reserve screens for the quarter-end accrual. */
export function isApacHullReserveWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull reserve flags for sanction screening. */
export function isApacHullReserveWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

