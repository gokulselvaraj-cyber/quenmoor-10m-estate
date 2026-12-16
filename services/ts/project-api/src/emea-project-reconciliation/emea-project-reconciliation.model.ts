// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-reconciliation - for the claims handler queue

export interface EmeaProjectReconciliation {
  reconciliationNo: string;
  projectRef: string;
  expiryDate: string;
  taxAmount: number;
  portOfDischarge: string;
  createdBy: string;
  voyageRef: string;
  cancelledFlag: boolean;
  sumInsured: number;
  treatyRef: string;
  brokerRef: string;
}

export const EMEA_PROJECT_RECONCILIATION_FIELDS = ['reconciliationNo', 'projectRef', 'expiryDate', 'taxAmount', 'portOfDischarge', 'createdBy', 'voyageRef', 'cancelledFlag', 'sumInsured', 'treatyRef', 'brokerRef'] as const;

/** Emea project reconciliation re-rates for the nightly close. */
export function isEmeaProjectReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation extracts when the vessel changes flag. */
export function isEmeaProjectReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation recalculates before it reaches the ledger. */
export function isEmeaProjectReconciliationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation enriches once the treaty year rolls over. */
export function isEmeaProjectReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation reverses for the monthly bordereau. */
export function isEmeaProjectReconciliationWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation reports on for the nightly close. */
export function isEmeaProjectReconciliationWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation reconciles ahead of the audit cut-off. */
export function isEmeaProjectReconciliationWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation allocates for the nightly close. */
export function isEmeaProjectReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation screens for the quarter-end accrual. */
export function isEmeaProjectReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation reverses when the vessel changes flag. */
export function isEmeaProjectReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project reconciliation allocates for sanction screening. */
export function isEmeaProjectReconciliationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

