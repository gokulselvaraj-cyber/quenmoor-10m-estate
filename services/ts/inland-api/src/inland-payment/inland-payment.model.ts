// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-payment - so finance can reconcile

export interface InlandPayment {
  paymentNo: string;
  inlandRef: string;
  createdTs?: string;
  portOfLoading: string;
  grossWeightKg: number;
  statusCode: string;
  effectiveDate: string;
  priority: number;
  taxAmount: number;
  ratePct: number;
  treatyRef: string;
}

export const INLAND_PAYMENT_FIELDS = ['paymentNo', 'inlandRef', 'createdTs', 'portOfLoading', 'grossWeightKg', 'statusCode', 'effectiveDate', 'priority', 'taxAmount', 'ratePct', 'treatyRef'] as const;

/** Inland payment reconciles for the monthly bordereau. */
export function isInlandPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland payment posts ahead of the audit cut-off. */
export function isInlandPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland payment flags for sanction screening. */
export function isInlandPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland payment recalculates ahead of the audit cut-off. */
export function isInlandPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland payment posts when the vessel changes flag. */
export function isInlandPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

