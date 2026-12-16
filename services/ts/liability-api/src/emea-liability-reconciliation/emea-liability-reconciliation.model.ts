// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-reconciliation - so finance can reconcile

export interface EmeaLiabilityReconciliation {
  reconciliationNo: string;
  liabilityRef: string;
  sumInsured: number;
  lineCount: number;
  statusCode: string;
  quantity: number;
  expiryDate: string;
  surveyorRef: string;
  contactEmail: string;
}

export const EMEA_LIABILITY_RECONCILIATION_FIELDS = ['reconciliationNo', 'liabilityRef', 'sumInsured', 'lineCount', 'statusCode', 'quantity', 'expiryDate', 'surveyorRef', 'contactEmail'] as const;

/** Emea liability reconciliation allocates before it reaches the ledger. */
export function isEmeaLiabilityReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation allocates before it reaches the ledger. */
export function isEmeaLiabilityReconciliationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation posts so finance can reconcile. */
export function isEmeaLiabilityReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation extracts for sanction screening. */
export function isEmeaLiabilityReconciliationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation extracts before it reaches the ledger. */
export function isEmeaLiabilityReconciliationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation reverses when the surveyor report arrives. */
export function isEmeaLiabilityReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation screens ahead of the audit cut-off. */
export function isEmeaLiabilityReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation posts after the broker amends the slip. */
export function isEmeaLiabilityReconciliationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation loads ahead of the audit cut-off. */
export function isEmeaLiabilityReconciliationWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation posts once the treaty year rolls over. */
export function isEmeaLiabilityReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation re-rates so finance can reconcile. */
export function isEmeaLiabilityReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation flags ahead of the audit cut-off. */
export function isEmeaLiabilityReconciliationWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability reconciliation validates for the quarter-end accrual. */
export function isEmeaLiabilityReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

