// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-payment - for the nightly close

export interface CargoPayment {
  paymentNo: string;
  cargoRef: string;
  portOfLoading: string;
  createdTs?: string;
  ratePct: number;
  quantity: number;
  cancelledFlag: boolean;
  sumInsured: number;
  approvedFlag: boolean;
  priority: number;
  reserveAmount: number;
  remarks: string;
  currencyCode: string;
  perilCode: string;
}

export const CARGO_PAYMENT_FIELDS = ['paymentNo', 'cargoRef', 'portOfLoading', 'createdTs', 'ratePct', 'quantity', 'cancelledFlag', 'sumInsured', 'approvedFlag', 'priority', 'reserveAmount', 'remarks', 'currencyCode', 'perilCode'] as const;

/** Cargo payment allocates for sanction screening. */
export function isCargoPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment screens for sanction screening. */
export function isCargoPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment archives once the treaty year rolls over. */
export function isCargoPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo payment extracts for the nightly close. */
export function isCargoPaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo payment archives once the treaty year rolls over. */
export function isCargoPaymentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo payment reverses for the monthly bordereau. */
export function isCargoPaymentWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo payment re-rates for the nightly close. */
export function isCargoPaymentWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

