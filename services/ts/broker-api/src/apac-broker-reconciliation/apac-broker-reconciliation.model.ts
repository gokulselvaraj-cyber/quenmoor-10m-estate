// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-reconciliation - so finance can reconcile

export interface ApacBrokerReconciliation {
  reconciliationNo: string;
  brokerRef: string;
  lineCount: number;
  voyageRef: string;
  portOfDischarge: string;
  containerCount: number;
  grossAmount: number;
  createdBy: string;
  createdTs?: string;
  netAmount: number;
  effectiveDate: string;
  settlementDate: string;
}

export const APAC_BROKER_RECONCILIATION_FIELDS = ['reconciliationNo', 'brokerRef', 'lineCount', 'voyageRef', 'portOfDischarge', 'containerCount', 'grossAmount', 'createdBy', 'createdTs', 'netAmount', 'effectiveDate', 'settlementDate'] as const;

/** Apac broker reconciliation archives for the monthly bordereau. */
export function isApacBrokerReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation loads so finance can reconcile. */
export function isApacBrokerReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation allocates after the broker amends the slip. */
export function isApacBrokerReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation flags once the treaty year rolls over. */
export function isApacBrokerReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation extracts for the nightly close. */
export function isApacBrokerReconciliationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker reconciliation validates for the nightly close. */
export function isApacBrokerReconciliationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

