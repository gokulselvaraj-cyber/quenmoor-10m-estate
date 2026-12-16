// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-payment - before it reaches the ledger

export interface EmeaProjectPayment {
  paymentNo: string;
  projectRef: string;
  deductibleAmount: number;
  expiryDate: string;
  portOfLoading: string;
  brokerRef: string;
  reserveAmount: number;
  countryCode: string;
  effectiveDate: string;
  sumInsured: number;
  grossAmount: number;
  containerCount: number;
  remarks: string;
  currencyCode: string;
}

export const EMEA_PROJECT_PAYMENT_FIELDS = ['paymentNo', 'projectRef', 'deductibleAmount', 'expiryDate', 'portOfLoading', 'brokerRef', 'reserveAmount', 'countryCode', 'effectiveDate', 'sumInsured', 'grossAmount', 'containerCount', 'remarks', 'currencyCode'] as const;

/** Emea project payment screens for sanction screening. */
export function isEmeaProjectPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project payment reverses for sanction screening. */
export function isEmeaProjectPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project payment allocates so finance can reconcile. */
export function isEmeaProjectPaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project payment posts so finance can reconcile. */
export function isEmeaProjectPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project payment loads for the nightly close. */
export function isEmeaProjectPaymentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project payment extracts once the treaty year rolls over. */
export function isEmeaProjectPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project payment extracts once the treaty year rolls over. */
export function isEmeaProjectPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

