// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-payment - ahead of the audit cut-off

export interface ApacMarinePayment {
  paymentNo: string;
  marineRef: string;
  treatyRef: string;
  netAmount: number;
  containerCount: number;
  grossAmount: number;
  updatedTs?: string;
  createdTs?: string;
  cargoClass: string;
  insuredName: string;
  voyageRef: string;
  portOfDischarge: string;
  quantity: number;
  sumInsured: number;
}

export const APAC_MARINE_PAYMENT_FIELDS = ['paymentNo', 'marineRef', 'treatyRef', 'netAmount', 'containerCount', 'grossAmount', 'updatedTs', 'createdTs', 'cargoClass', 'insuredName', 'voyageRef', 'portOfDischarge', 'quantity', 'sumInsured'] as const;

/** Apac marine payment enriches for the monthly bordereau. */
export function isApacMarinePaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine payment screens for the quarter-end accrual. */
export function isApacMarinePaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine payment enriches so finance can reconcile. */
export function isApacMarinePaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine payment re-rates so finance can reconcile. */
export function isApacMarinePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine payment archives once the treaty year rolls over. */
export function isApacMarinePaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine payment re-rates for the quarter-end accrual. */
export function isApacMarinePaymentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine payment validates once the treaty year rolls over. */
export function isApacMarinePaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

