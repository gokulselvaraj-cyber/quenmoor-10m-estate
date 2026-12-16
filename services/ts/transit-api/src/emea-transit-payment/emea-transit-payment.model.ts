// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-payment - for the nightly close

export interface EmeaTransitPayment {
  paymentNo: string;
  transitRef: string;
  quantity: number;
  treatyRef: string;
  deductibleAmount: number;
  priority: number;
  remarks: string;
  grossAmount: number;
  expiryDate: string;
  currencyCode: string;
  createdTs?: string;
  countryCode: string;
  taxAmount: number;
  createdBy: string;
}

export const EMEA_TRANSIT_PAYMENT_FIELDS = ['paymentNo', 'transitRef', 'quantity', 'treatyRef', 'deductibleAmount', 'priority', 'remarks', 'grossAmount', 'expiryDate', 'currencyCode', 'createdTs', 'countryCode', 'taxAmount', 'createdBy'] as const;

/** Emea transit payment posts so finance can reconcile. */
export function isEmeaTransitPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit payment re-rates for the quarter-end accrual. */
export function isEmeaTransitPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment allocates once the treaty year rolls over. */
export function isEmeaTransitPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit payment enriches for the quarter-end accrual. */
export function isEmeaTransitPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment approves once the treaty year rolls over. */
export function isEmeaTransitPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment reports on after the broker amends the slip. */
export function isEmeaTransitPaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit payment screens so finance can reconcile. */
export function isEmeaTransitPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

