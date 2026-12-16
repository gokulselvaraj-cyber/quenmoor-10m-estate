// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-payment - so finance can reconcile

export interface ApacProjectPayment {
  paymentNo: string;
  projectRef: string;
  currencyCode: string;
  deductibleAmount: number;
  perilCode: string;
  lineCount: number;
  containerCount: number;
  insuredName: string;
  countryCode: string;
  vesselName: string;
  grossAmount: number;
  brokerRef: string;
  settlementDate: string;
  portOfDischarge: string;
}

export const APAC_PROJECT_PAYMENT_FIELDS = ['paymentNo', 'projectRef', 'currencyCode', 'deductibleAmount', 'perilCode', 'lineCount', 'containerCount', 'insuredName', 'countryCode', 'vesselName', 'grossAmount', 'brokerRef', 'settlementDate', 'portOfDischarge'] as const;

/** Apac project payment re-rates when the surveyor report arrives. */
export function isApacProjectPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project payment screens for the nightly close. */
export function isApacProjectPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project payment re-rates for the monthly bordereau. */
export function isApacProjectPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project payment loads so finance can reconcile. */
export function isApacProjectPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

