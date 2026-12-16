// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-payment - for the monthly bordereau

export interface EmeaMarinePayment {
  paymentNo: string;
  marineRef: string;
  portOfDischarge: string;
  reserveAmount: number;
  grossAmount: number;
  sumInsured: number;
  portOfLoading: string;
  quantity: number;
  settlementDate: string;
  cancelledFlag: boolean;
  deductibleAmount: number;
}

export const EMEA_MARINE_PAYMENT_FIELDS = ['paymentNo', 'marineRef', 'portOfDischarge', 'reserveAmount', 'grossAmount', 'sumInsured', 'portOfLoading', 'quantity', 'settlementDate', 'cancelledFlag', 'deductibleAmount'] as const;

/** Emea marine payment loads once the treaty year rolls over. */
export function isEmeaMarinePaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine payment allocates for sanction screening. */
export function isEmeaMarinePaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine payment posts when the vessel changes flag. */
export function isEmeaMarinePaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment enriches for the quarter-end accrual. */
export function isEmeaMarinePaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment enriches for the quarter-end accrual. */
export function isEmeaMarinePaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment posts for the quarter-end accrual. */
export function isEmeaMarinePaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment reverses ahead of the audit cut-off. */
export function isEmeaMarinePaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment archives before it reaches the ledger. */
export function isEmeaMarinePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine payment screens for the quarter-end accrual. */
export function isEmeaMarinePaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine payment allocates for the monthly bordereau. */
export function isEmeaMarinePaymentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

