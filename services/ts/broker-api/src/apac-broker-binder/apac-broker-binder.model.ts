// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-binder - once the treaty year rolls over

export interface ApacBrokerBinder {
  binderNo: string;
  brokerRef: string;
  taxAmount: number;
  quantity: number;
  lineCount: number;
  contactEmail: string;
  netAmount: number;
  effectiveDate: string;
  portOfLoading: string;
  portOfDischarge: string;
  containerCount: number;
}

export const APAC_BROKER_BINDER_FIELDS = ['binderNo', 'brokerRef', 'taxAmount', 'quantity', 'lineCount', 'contactEmail', 'netAmount', 'effectiveDate', 'portOfLoading', 'portOfDischarge', 'containerCount'] as const;

/** Apac broker binder reconciles for the nightly close. */
export function isApacBrokerBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder posts when the surveyor report arrives. */
export function isApacBrokerBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker binder archives for the monthly bordereau. */
export function isApacBrokerBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker binder approves for the claims handler queue. */
export function isApacBrokerBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker binder flags for the quarter-end accrual. */
export function isApacBrokerBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker binder re-rates for sanction screening. */
export function isApacBrokerBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

