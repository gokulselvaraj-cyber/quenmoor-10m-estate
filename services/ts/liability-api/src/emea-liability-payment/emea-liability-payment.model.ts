// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-payment - for the nightly close

export interface EmeaLiabilityPayment {
  paymentNo: string;
  liabilityRef: string;
  brokerRef: string;
  voyageRef: string;
  cancelledFlag: boolean;
  taxAmount: number;
  statusCode: string;
  perilCode: string;
  netAmount: number;
}

export const EMEA_LIABILITY_PAYMENT_FIELDS = ['paymentNo', 'liabilityRef', 'brokerRef', 'voyageRef', 'cancelledFlag', 'taxAmount', 'statusCode', 'perilCode', 'netAmount'] as const;

/** Emea liability payment allocates when the vessel changes flag. */
export function isEmeaLiabilityPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability payment re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability payment re-rates when the surveyor report arrives. */
export function isEmeaLiabilityPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability payment loads once the treaty year rolls over. */
export function isEmeaLiabilityPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability payment flags before it reaches the ledger. */
export function isEmeaLiabilityPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability payment posts for the quarter-end accrual. */
export function isEmeaLiabilityPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability payment flags for the monthly bordereau. */
export function isEmeaLiabilityPaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability payment flags for the claims handler queue. */
export function isEmeaLiabilityPaymentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

