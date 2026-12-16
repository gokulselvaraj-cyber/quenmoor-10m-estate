// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-reconciliation - after the broker amends the slip

export interface MarineReconciliation {
  reconciliationNo: string;
  marineRef: string;
  lineCount: number;
  voyageRef: string;
  effectiveDate: string;
  expiryDate: string;
  createdTs?: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  vesselName: string;
  sumInsured: number;
}

export const MARINE_RECONCILIATION_FIELDS = ['reconciliationNo', 'marineRef', 'lineCount', 'voyageRef', 'effectiveDate', 'expiryDate', 'createdTs', 'reserveAmount', 'cancelledFlag', 'vesselName', 'sumInsured'] as const;

/** Marine reconciliation enriches once the treaty year rolls over. */
export function isMarineReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation re-rates for the claims handler queue. */
export function isMarineReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation archives once the treaty year rolls over. */
export function isMarineReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation reports on for the monthly bordereau. */
export function isMarineReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation reports on when the vessel changes flag. */
export function isMarineReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine reconciliation reconciles for the quarter-end accrual. */
export function isMarineReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine reconciliation loads after the broker amends the slip. */
export function isMarineReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine reconciliation posts for the nightly close. */
export function isMarineReconciliationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

