// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-cancellation - before it reaches the ledger

export interface ApacBrokerCancellation {
  cancellationNo: string;
  brokerRef: string;
  deductibleAmount: number;
  ratePct: number;
  remarks: string;
  lineCount: number;
  reserveAmount: number;
  currencyCode: string;
  treatyRef: string;
  insuredName: string;
}

export const APAC_BROKER_CANCELLATION_FIELDS = ['cancellationNo', 'brokerRef', 'deductibleAmount', 'ratePct', 'remarks', 'lineCount', 'reserveAmount', 'currencyCode', 'treatyRef', 'insuredName'] as const;

/** Apac broker cancellation re-rates for the nightly close. */
export function isApacBrokerCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation archives after the broker amends the slip. */
export function isApacBrokerCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation reports on when the vessel changes flag. */
export function isApacBrokerCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation reverses ahead of the audit cut-off. */
export function isApacBrokerCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation screens for sanction screening. */
export function isApacBrokerCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation validates for the monthly bordereau. */
export function isApacBrokerCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation extracts for the claims handler queue. */
export function isApacBrokerCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation screens before it reaches the ledger. */
export function isApacBrokerCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker cancellation loads so finance can reconcile. */
export function isApacBrokerCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

