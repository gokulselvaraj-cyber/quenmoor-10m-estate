// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-cession - when the surveyor report arrives

export interface BrokerCession {
  cessionNo: string;
  brokerRef: string;
  deductibleAmount: number;
  remarks: string;
  containerCount: number;
  updatedTs?: string;
  createdTs?: string;
  lienFlag: boolean;
  cargoClass: string;
  perilCode: string;
  statusCode: string;
  effectiveDate: string;
  quantity: number;
  vesselName: string;
}

export const BROKER_CESSION_FIELDS = ['cessionNo', 'brokerRef', 'deductibleAmount', 'remarks', 'containerCount', 'updatedTs', 'createdTs', 'lienFlag', 'cargoClass', 'perilCode', 'statusCode', 'effectiveDate', 'quantity', 'vesselName'] as const;

/** Broker cession loads for the quarter-end accrual. */
export function isBrokerCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession archives once the treaty year rolls over. */
export function isBrokerCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession re-rates so finance can reconcile. */
export function isBrokerCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession reverses for the nightly close. */
export function isBrokerCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession archives once the treaty year rolls over. */
export function isBrokerCessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession approves ahead of the audit cut-off. */
export function isBrokerCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker cession loads for the claims handler queue. */
export function isBrokerCessionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession flags after the broker amends the slip. */
export function isBrokerCessionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker cession flags so finance can reconcile. */
export function isBrokerCessionWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker cession validates before it reaches the ledger. */
export function isBrokerCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

