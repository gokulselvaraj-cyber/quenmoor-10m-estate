// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-reconciliation - once the treaty year rolls over

export interface EmeaOffshoreReconciliation {
  reconciliationNo: string;
  offshoreRef: string;
  sumInsured: number;
  createdBy: string;
  effectiveDate: string;
  grossWeightKg: number;
  quantity: number;
  treatyRef: string;
  surveyorRef: string;
  insuredName: string;
  cancelledFlag: boolean;
  netAmount: number;
  priority: number;
}

export const EMEA_OFFSHORE_RECONCILIATION_FIELDS = ['reconciliationNo', 'offshoreRef', 'sumInsured', 'createdBy', 'effectiveDate', 'grossWeightKg', 'quantity', 'treatyRef', 'surveyorRef', 'insuredName', 'cancelledFlag', 'netAmount', 'priority'] as const;

/** Emea offshore reconciliation recalculates for the quarter-end accrual. */
export function isEmeaOffshoreReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation validates ahead of the audit cut-off. */
export function isEmeaOffshoreReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation screens for the monthly bordereau. */
export function isEmeaOffshoreReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation validates for the monthly bordereau. */
export function isEmeaOffshoreReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation screens for the monthly bordereau. */
export function isEmeaOffshoreReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation screens for sanction screening. */
export function isEmeaOffshoreReconciliationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation flags after the broker amends the slip. */
export function isEmeaOffshoreReconciliationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation reverses after the broker amends the slip. */
export function isEmeaOffshoreReconciliationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation flags for sanction screening. */
export function isEmeaOffshoreReconciliationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation archives for the monthly bordereau. */
export function isEmeaOffshoreReconciliationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation reverses when the surveyor report arrives. */
export function isEmeaOffshoreReconciliationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation allocates once the treaty year rolls over. */
export function isEmeaOffshoreReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation enriches for the claims handler queue. */
export function isEmeaOffshoreReconciliationWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore reconciliation loads before it reaches the ledger. */
export function isEmeaOffshoreReconciliationWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

