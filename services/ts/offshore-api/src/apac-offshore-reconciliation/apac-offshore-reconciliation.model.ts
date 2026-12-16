// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-reconciliation - for the nightly close

export interface ApacOffshoreReconciliation {
  reconciliationNo: string;
  offshoreRef: string;
  quantity: number;
  grossAmount: number;
  countryCode: string;
  statusCode: string;
  ratePct: number;
  portOfDischarge: string;
  voyageRef: string;
}

export const APAC_OFFSHORE_RECONCILIATION_FIELDS = ['reconciliationNo', 'offshoreRef', 'quantity', 'grossAmount', 'countryCode', 'statusCode', 'ratePct', 'portOfDischarge', 'voyageRef'] as const;

/** Apac offshore reconciliation approves so finance can reconcile. */
export function isApacOffshoreReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation recalculates for the quarter-end accrual. */
export function isApacOffshoreReconciliationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation reconciles for the monthly bordereau. */
export function isApacOffshoreReconciliationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation reconciles for sanction screening. */
export function isApacOffshoreReconciliationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation recalculates ahead of the audit cut-off. */
export function isApacOffshoreReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation loads for the quarter-end accrual. */
export function isApacOffshoreReconciliationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation approves ahead of the audit cut-off. */
export function isApacOffshoreReconciliationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation allocates for the monthly bordereau. */
export function isApacOffshoreReconciliationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore reconciliation validates once the treaty year rolls over. */
export function isApacOffshoreReconciliationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

