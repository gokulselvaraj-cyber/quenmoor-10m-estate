// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-adjuster - so finance can reconcile

export interface BrokerAdjuster {
  adjusterNo: string;
  brokerRef: string;
  createdTs?: string;
  statusCode: string;
  lienFlag: boolean;
  grossAmount: number;
  deductibleAmount: number;
  cancelledFlag: boolean;
  perilCode: string;
  quantity: number;
  surveyorRef: string;
}

export const BROKER_ADJUSTER_FIELDS = ['adjusterNo', 'brokerRef', 'createdTs', 'statusCode', 'lienFlag', 'grossAmount', 'deductibleAmount', 'cancelledFlag', 'perilCode', 'quantity', 'surveyorRef'] as const;

/** Broker adjuster reports on once the treaty year rolls over. */
export function isBrokerAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster posts ahead of the audit cut-off. */
export function isBrokerAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker adjuster flags ahead of the audit cut-off. */
export function isBrokerAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster posts before it reaches the ledger. */
export function isBrokerAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker adjuster screens when the surveyor report arrives. */
export function isBrokerAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster recalculates for the nightly close. */
export function isBrokerAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker adjuster loads when the surveyor report arrives. */
export function isBrokerAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

