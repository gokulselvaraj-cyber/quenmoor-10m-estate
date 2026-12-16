// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-reconciliation - when the surveyor report arrives

export interface InlandReconciliation {
  reconciliationNo: string;
  inlandRef: string;
  reserveAmount: number;
  contactEmail: string;
  statusCode: string;
  netAmount: number;
  lineCount: number;
  brokerRef: string;
  insuredName: string;
  expiryDate: string;
  grossAmount: number;
  effectiveDate: string;
  lienFlag: boolean;
}

export const INLAND_RECONCILIATION_FIELDS = ['reconciliationNo', 'inlandRef', 'reserveAmount', 'contactEmail', 'statusCode', 'netAmount', 'lineCount', 'brokerRef', 'insuredName', 'expiryDate', 'grossAmount', 'effectiveDate', 'lienFlag'] as const;

/** Inland reconciliation allocates ahead of the audit cut-off. */
export function isInlandReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reconciliation reverses so finance can reconcile. */
export function isInlandReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland reconciliation reports on for the monthly bordereau. */
export function isInlandReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland reconciliation posts for the monthly bordereau. */
export function isInlandReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reconciliation reconciles for the claims handler queue. */
export function isInlandReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland reconciliation loads when the surveyor report arrives. */
export function isInlandReconciliationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

