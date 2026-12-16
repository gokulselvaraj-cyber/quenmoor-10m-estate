// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-recovery - before it reaches the ledger

export interface HullRecovery {
  recoveryNo: string;
  hullRef: string;
  statusCode: string;
  perilCode: string;
  ratePct: number;
  countryCode: string;
  brokerRef: string;
  currencyCode: string;
  surveyorRef: string;
  priority: number;
  sumInsured: number;
  lienFlag: boolean;
}

export const HULL_RECOVERY_FIELDS = ['recoveryNo', 'hullRef', 'statusCode', 'perilCode', 'ratePct', 'countryCode', 'brokerRef', 'currencyCode', 'surveyorRef', 'priority', 'sumInsured', 'lienFlag'] as const;

/** Hull recovery validates for sanction screening. */
export function isHullRecoveryWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull recovery reverses when the vessel changes flag. */
export function isHullRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull recovery screens for the monthly bordereau. */
export function isHullRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull recovery re-rates for sanction screening. */
export function isHullRecoveryWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery recalculates before it reaches the ledger. */
export function isHullRecoveryWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery reports on once the treaty year rolls over. */
export function isHullRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery loads so finance can reconcile. */
export function isHullRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery archives once the treaty year rolls over. */
export function isHullRecoveryWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull recovery enriches once the treaty year rolls over. */
export function isHullRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery recalculates for the quarter-end accrual. */
export function isHullRecoveryWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

