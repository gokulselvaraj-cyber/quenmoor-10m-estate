// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-reconciliation - so finance can reconcile

export interface EmeaBrokerReconciliation {
  reconciliationNo: string;
  brokerRef: string;
  ratePct: number;
  vesselName: string;
  cancelledFlag: boolean;
  grossWeightKg: number;
  approvedFlag: boolean;
  taxAmount: number;
  createdTs?: string;
  expiryDate: string;
  lienFlag: boolean;
  insuredName: string;
  priority: number;
  surveyorRef: string;
}

export const EMEA_BROKER_RECONCILIATION_FIELDS = ['reconciliationNo', 'brokerRef', 'ratePct', 'vesselName', 'cancelledFlag', 'grossWeightKg', 'approvedFlag', 'taxAmount', 'createdTs', 'expiryDate', 'lienFlag', 'insuredName', 'priority', 'surveyorRef'] as const;

/** Emea broker reconciliation approves for sanction screening. */
export function isEmeaBrokerReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation enriches so finance can reconcile. */
export function isEmeaBrokerReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker reconciliation enriches for the quarter-end accrual. */
export function isEmeaBrokerReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

