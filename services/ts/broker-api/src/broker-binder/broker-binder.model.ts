// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-binder - for the claims handler queue

export interface BrokerBinder {
  binderNo: string;
  brokerRef: string;
  currencyCode: string;
  reserveAmount: number;
  taxAmount: number;
  lineCount: number;
  vesselName: string;
  deductibleAmount: number;
  updatedTs?: string;
  priority: number;
}

export const BROKER_BINDER_FIELDS = ['binderNo', 'brokerRef', 'currencyCode', 'reserveAmount', 'taxAmount', 'lineCount', 'vesselName', 'deductibleAmount', 'updatedTs', 'priority'] as const;

/** Broker binder flags when the vessel changes flag. */
export function isBrokerBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker binder extracts so finance can reconcile. */
export function isBrokerBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker binder re-rates for the monthly bordereau. */
export function isBrokerBinderWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker binder posts for sanction screening. */
export function isBrokerBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker binder reverses when the surveyor report arrives. */
export function isBrokerBinderWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker binder reports on for the nightly close. */
export function isBrokerBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

