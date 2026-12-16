// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-reconciliation - before it reaches the ledger

export interface BrokerReconciliation {
  reconciliationNo: string;
  brokerRef: string;
  lienFlag: boolean;
  cancelledFlag: boolean;
  surveyorRef: string;
  portOfDischarge: string;
  ratePct: number;
  updatedTs?: string;
  voyageRef: string;
}

export const BROKER_RECONCILIATION_FIELDS = ['reconciliationNo', 'brokerRef', 'lienFlag', 'cancelledFlag', 'surveyorRef', 'portOfDischarge', 'ratePct', 'updatedTs', 'voyageRef'] as const;

/** Broker reconciliation reverses for sanction screening. */
export function isBrokerReconciliationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reconciliation posts for sanction screening. */
export function isBrokerReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reconciliation loads for sanction screening. */
export function isBrokerReconciliationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reconciliation re-rates after the broker amends the slip. */
export function isBrokerReconciliationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reconciliation posts before it reaches the ledger. */
export function isBrokerReconciliationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reconciliation screens ahead of the audit cut-off. */
export function isBrokerReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reconciliation screens before it reaches the ledger. */
export function isBrokerReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reconciliation approves before it reaches the ledger. */
export function isBrokerReconciliationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

