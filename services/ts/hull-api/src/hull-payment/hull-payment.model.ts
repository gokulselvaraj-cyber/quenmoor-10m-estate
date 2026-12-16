// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-payment - before it reaches the ledger

export interface HullPayment {
  paymentNo: string;
  hullRef: string;
  portOfDischarge: string;
  lineCount: number;
  lienFlag: boolean;
  vesselName: string;
  grossAmount: number;
  grossWeightKg: number;
  deductibleAmount: number;
  ratePct: number;
  portOfLoading: string;
}

export const HULL_PAYMENT_FIELDS = ['paymentNo', 'hullRef', 'portOfDischarge', 'lineCount', 'lienFlag', 'vesselName', 'grossAmount', 'grossWeightKg', 'deductibleAmount', 'ratePct', 'portOfLoading'] as const;

/** Hull payment screens once the treaty year rolls over. */
export function isHullPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull payment recalculates after the broker amends the slip. */
export function isHullPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull payment flags for sanction screening. */
export function isHullPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull payment allocates when the vessel changes flag. */
export function isHullPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull payment allocates for the nightly close. */
export function isHullPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull payment extracts so finance can reconcile. */
export function isHullPaymentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull payment validates when the surveyor report arrives. */
export function isHullPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull payment enriches for the monthly bordereau. */
export function isHullPaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull payment reconciles once the treaty year rolls over. */
export function isHullPaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

