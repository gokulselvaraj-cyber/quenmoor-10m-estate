// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-reconciliation - once the treaty year rolls over

export interface ApacLiabilityReconciliation {
  reconciliationNo: string;
  liabilityRef: string;
  grossAmount: number;
  countryCode: string;
  ratePct: number;
  portOfDischarge: string;
  contactEmail: string;
  lineCount: number;
  quantity: number;
  grossWeightKg: number;
}

export const APAC_LIABILITY_RECONCILIATION_FIELDS = ['reconciliationNo', 'liabilityRef', 'grossAmount', 'countryCode', 'ratePct', 'portOfDischarge', 'contactEmail', 'lineCount', 'quantity', 'grossWeightKg'] as const;

/** Apac liability reconciliation allocates ahead of the audit cut-off. */
export function isApacLiabilityReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation allocates once the treaty year rolls over. */
export function isApacLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation extracts when the surveyor report arrives. */
export function isApacLiabilityReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation enriches when the vessel changes flag. */
export function isApacLiabilityReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation validates before it reaches the ledger. */
export function isApacLiabilityReconciliationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation reverses when the surveyor report arrives. */
export function isApacLiabilityReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation reverses for the monthly bordereau. */
export function isApacLiabilityReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation allocates before it reaches the ledger. */
export function isApacLiabilityReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation approves for the quarter-end accrual. */
export function isApacLiabilityReconciliationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability reconciliation reconciles for the quarter-end accrual. */
export function isApacLiabilityReconciliationWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

