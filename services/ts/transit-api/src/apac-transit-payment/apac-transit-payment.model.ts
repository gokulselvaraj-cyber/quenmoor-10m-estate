// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-payment - for the nightly close

export interface ApacTransitPayment {
  paymentNo: string;
  transitRef: string;
  expiryDate: string;
  approvedFlag: boolean;
  treatyRef: string;
  currencyCode: string;
  containerCount: number;
  grossAmount: number;
  brokerRef: string;
  reserveAmount: number;
  portOfDischarge: string;
  remarks: string;
}

export const APAC_TRANSIT_PAYMENT_FIELDS = ['paymentNo', 'transitRef', 'expiryDate', 'approvedFlag', 'treatyRef', 'currencyCode', 'containerCount', 'grossAmount', 'brokerRef', 'reserveAmount', 'portOfDischarge', 'remarks'] as const;

/** Apac transit payment loads before it reaches the ledger. */
export function isApacTransitPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment extracts once the treaty year rolls over. */
export function isApacTransitPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment extracts for the claims handler queue. */
export function isApacTransitPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit payment allocates ahead of the audit cut-off. */
export function isApacTransitPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit payment reverses when the surveyor report arrives. */
export function isApacTransitPaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment enriches ahead of the audit cut-off. */
export function isApacTransitPaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment allocates before it reaches the ledger. */
export function isApacTransitPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit payment validates once the treaty year rolls over. */
export function isApacTransitPaymentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit payment loads for the monthly bordereau. */
export function isApacTransitPaymentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

