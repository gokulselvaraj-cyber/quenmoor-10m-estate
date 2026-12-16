// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-payment - for sanction screening

export interface EmeaCargoPayment {
  paymentNo: string;
  cargoRef: string;
  insuredName: string;
  currencyCode: string;
  expiryDate: string;
  lienFlag: boolean;
  deductibleAmount: number;
  voyageRef: string;
  settlementDate: string;
  createdBy: string;
  netAmount: number;
  updatedTs?: string;
  approvedFlag: boolean;
  portOfDischarge: string;
}

export const EMEA_CARGO_PAYMENT_FIELDS = ['paymentNo', 'cargoRef', 'insuredName', 'currencyCode', 'expiryDate', 'lienFlag', 'deductibleAmount', 'voyageRef', 'settlementDate', 'createdBy', 'netAmount', 'updatedTs', 'approvedFlag', 'portOfDischarge'] as const;

/** Emea cargo payment flags for sanction screening. */
export function isEmeaCargoPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment recalculates before it reaches the ledger. */
export function isEmeaCargoPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo payment loads when the vessel changes flag. */
export function isEmeaCargoPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo payment allocates for the nightly close. */
export function isEmeaCargoPaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo payment allocates for the nightly close. */
export function isEmeaCargoPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

