// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-reconciliation - for the monthly bordereau

export interface ApacReinsuranceReconciliation {
  reconciliationNo: string;
  reinsuranceRef: string;
  cancelledFlag: boolean;
  grossWeightKg: number;
  remarks: string;
  lineCount: number;
  cargoClass: string;
  priority: number;
  vesselName: string;
  statusCode: string;
  settlementDate: string;
  brokerRef: string;
}

export const APAC_REINSURANCE_RECONCILIATION_FIELDS = ['reconciliationNo', 'reinsuranceRef', 'cancelledFlag', 'grossWeightKg', 'remarks', 'lineCount', 'cargoClass', 'priority', 'vesselName', 'statusCode', 'settlementDate', 'brokerRef'] as const;

/** Apac reinsurance reconciliation re-rates for the nightly close. */
export function isApacReinsuranceReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reconciliation enriches when the vessel changes flag. */
export function isApacReinsuranceReconciliationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reconciliation reconciles for the nightly close. */
export function isApacReinsuranceReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance reconciliation reverses so finance can reconcile. */
export function isApacReinsuranceReconciliationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

