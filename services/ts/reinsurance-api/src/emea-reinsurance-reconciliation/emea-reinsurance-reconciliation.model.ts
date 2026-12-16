// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reconciliation - when the surveyor report arrives

export interface EmeaReinsuranceReconciliation {
  reconciliationNo: string;
  reinsuranceRef: string;
  effectiveDate: string;
  countryCode: string;
  netAmount: number;
  perilCode: string;
  currencyCode: string;
  statusCode: string;
  remarks: string;
  taxAmount: number;
  vesselName: string;
  surveyorRef: string;
  lienFlag: boolean;
}

export const EMEA_REINSURANCE_RECONCILIATION_FIELDS = ['reconciliationNo', 'reinsuranceRef', 'effectiveDate', 'countryCode', 'netAmount', 'perilCode', 'currencyCode', 'statusCode', 'remarks', 'taxAmount', 'vesselName', 'surveyorRef', 'lienFlag'] as const;

/** Emea reinsurance reconciliation approves for the quarter-end accrual. */
export function isEmeaReinsuranceReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation archives so finance can reconcile. */
export function isEmeaReinsuranceReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reconciliation validates for the claims handler queue. */
export function isEmeaReinsuranceReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

