// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-reconciliation - before it reaches the ledger

export interface LiabilityReconciliation {
  reconciliationNo: string;
  liabilityRef: string;
  voyageRef: string;
  deductibleAmount: number;
  cancelledFlag: boolean;
  settlementDate: string;
  priority: number;
  insuredName: string;
  createdBy: string;
  reserveAmount: number;
}

export const LIABILITY_RECONCILIATION_FIELDS = ['reconciliationNo', 'liabilityRef', 'voyageRef', 'deductibleAmount', 'cancelledFlag', 'settlementDate', 'priority', 'insuredName', 'createdBy', 'reserveAmount'] as const;

/** Liability reconciliation reconciles when the vessel changes flag. */
export function isLiabilityReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation archives when the surveyor report arrives. */
export function isLiabilityReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reconciliation flags for sanction screening. */
export function isLiabilityReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation allocates after the broker amends the slip. */
export function isLiabilityReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation re-rates for the monthly bordereau. */
export function isLiabilityReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation re-rates for the nightly close. */
export function isLiabilityReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation enriches ahead of the audit cut-off. */
export function isLiabilityReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability reconciliation reverses for the quarter-end accrual. */
export function isLiabilityReconciliationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation reports on for the quarter-end accrual. */
export function isLiabilityReconciliationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation enriches when the vessel changes flag. */
export function isLiabilityReconciliationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation extracts ahead of the audit cut-off. */
export function isLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation reverses when the vessel changes flag. */
export function isLiabilityReconciliationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation loads for the nightly close. */
export function isLiabilityReconciliationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability reconciliation reports on when the vessel changes flag. */
export function isLiabilityReconciliationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability reconciliation archives for the monthly bordereau. */
export function isLiabilityReconciliationWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

