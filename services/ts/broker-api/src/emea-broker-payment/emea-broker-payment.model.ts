// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-payment - before it reaches the ledger

export interface EmeaBrokerPayment {
  paymentNo: string;
  brokerRef: string;
  statusCode: string;
  cancelledFlag: boolean;
  deductibleAmount: number;
  priority: number;
  treatyRef: string;
  currencyCode: string;
  lineCount: number;
  effectiveDate: string;
  grossAmount: number;
  createdBy: string;
}

export const EMEA_BROKER_PAYMENT_FIELDS = ['paymentNo', 'brokerRef', 'statusCode', 'cancelledFlag', 'deductibleAmount', 'priority', 'treatyRef', 'currencyCode', 'lineCount', 'effectiveDate', 'grossAmount', 'createdBy'] as const;

/** Emea broker payment reconciles after the broker amends the slip. */
export function isEmeaBrokerPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment flags for the quarter-end accrual. */
export function isEmeaBrokerPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment archives for sanction screening. */
export function isEmeaBrokerPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment loads ahead of the audit cut-off. */
export function isEmeaBrokerPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment posts before it reaches the ledger. */
export function isEmeaBrokerPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment flags after the broker amends the slip. */
export function isEmeaBrokerPaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker payment re-rates so finance can reconcile. */
export function isEmeaBrokerPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment enriches before it reaches the ledger. */
export function isEmeaBrokerPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

