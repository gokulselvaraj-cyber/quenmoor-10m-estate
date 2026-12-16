// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-reconciliation - ahead of the audit cut-off

export interface ApacMarineReconciliation {
  reconciliationNo: string;
  marineRef: string;
  perilCode: string;
  brokerRef: string;
  updatedTs?: string;
  settlementDate: string;
  createdBy: string;
  countryCode: string;
  netAmount: number;
  treatyRef: string;
  voyageRef: string;
  createdTs?: string;
}

export const APAC_MARINE_RECONCILIATION_FIELDS = ['reconciliationNo', 'marineRef', 'perilCode', 'brokerRef', 'updatedTs', 'settlementDate', 'createdBy', 'countryCode', 'netAmount', 'treatyRef', 'voyageRef', 'createdTs'] as const;

/** Apac marine reconciliation posts for the nightly close. */
export function isApacMarineReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation extracts for the claims handler queue. */
export function isApacMarineReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation enriches when the surveyor report arrives. */
export function isApacMarineReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reconciles for the monthly bordereau. */
export function isApacMarineReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation recalculates for the claims handler queue. */
export function isApacMarineReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation screens for the quarter-end accrual. */
export function isApacMarineReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation enriches when the surveyor report arrives. */
export function isApacMarineReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation enriches for the monthly bordereau. */
export function isApacMarineReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation reports on for sanction screening. */
export function isApacMarineReconciliationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine reconciliation posts before it reaches the ledger. */
export function isApacMarineReconciliationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

