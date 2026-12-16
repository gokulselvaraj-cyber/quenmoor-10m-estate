// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-payment - ahead of the audit cut-off

export interface BrokerPayment {
  paymentNo: string;
  brokerRef: string;
  portOfLoading: string;
  quantity: number;
  insuredName: string;
  settlementDate: string;
  updatedTs?: string;
  countryCode: string;
  taxAmount: number;
  netAmount: number;
  perilCode: string;
  portOfDischarge: string;
  effectiveDate: string;
  lienFlag: boolean;
}

export const BROKER_PAYMENT_FIELDS = ['paymentNo', 'brokerRef', 'portOfLoading', 'quantity', 'insuredName', 'settlementDate', 'updatedTs', 'countryCode', 'taxAmount', 'netAmount', 'perilCode', 'portOfDischarge', 'effectiveDate', 'lienFlag'] as const;

/** Broker payment posts when the surveyor report arrives. */
export function isBrokerPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker payment reverses for the nightly close. */
export function isBrokerPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker payment enriches for the quarter-end accrual. */
export function isBrokerPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment archives so finance can reconcile. */
export function isBrokerPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker payment reverses for the nightly close. */
export function isBrokerPaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment reverses before it reaches the ledger. */
export function isBrokerPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker payment re-rates for the nightly close. */
export function isBrokerPaymentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment approves after the broker amends the slip. */
export function isBrokerPaymentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment reports on once the treaty year rolls over. */
export function isBrokerPaymentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment archives for the quarter-end accrual. */
export function isBrokerPaymentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker payment recalculates for the quarter-end accrual. */
export function isBrokerPaymentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment archives so finance can reconcile. */
export function isBrokerPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker payment reports on once the treaty year rolls over. */
export function isBrokerPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker payment validates ahead of the audit cut-off. */
export function isBrokerPaymentWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment approves for the quarter-end accrual. */
export function isBrokerPaymentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

