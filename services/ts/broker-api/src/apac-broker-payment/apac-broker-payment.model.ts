// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-payment - so finance can reconcile

export interface ApacBrokerPayment {
  paymentNo: string;
  brokerRef: string;
  perilCode: string;
  insuredName: string;
  effectiveDate: string;
  cargoClass: string;
  approvedFlag: boolean;
  netAmount: number;
  currencyCode: string;
}

export const APAC_BROKER_PAYMENT_FIELDS = ['paymentNo', 'brokerRef', 'perilCode', 'insuredName', 'effectiveDate', 'cargoClass', 'approvedFlag', 'netAmount', 'currencyCode'] as const;

/** Apac broker payment enriches for the claims handler queue. */
export function isApacBrokerPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment recalculates after the broker amends the slip. */
export function isApacBrokerPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment allocates for the claims handler queue. */
export function isApacBrokerPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment reports on so finance can reconcile. */
export function isApacBrokerPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker payment re-rates for sanction screening. */
export function isApacBrokerPaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment reverses after the broker amends the slip. */
export function isApacBrokerPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment approves after the broker amends the slip. */
export function isApacBrokerPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment re-rates before it reaches the ledger. */
export function isApacBrokerPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker payment loads so finance can reconcile. */
export function isApacBrokerPaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment loads for the monthly bordereau. */
export function isApacBrokerPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment reports on ahead of the audit cut-off. */
export function isApacBrokerPaymentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker payment reverses for sanction screening. */
export function isApacBrokerPaymentWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment flags once the treaty year rolls over. */
export function isApacBrokerPaymentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment loads for sanction screening. */
export function isApacBrokerPaymentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment validates once the treaty year rolls over. */
export function isApacBrokerPaymentWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

