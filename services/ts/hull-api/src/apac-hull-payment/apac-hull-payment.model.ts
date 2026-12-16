// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-payment - for sanction screening

export interface ApacHullPayment {
  paymentNo: string;
  hullRef: string;
  lienFlag: boolean;
  cancelledFlag: boolean;
  netAmount: number;
  deductibleAmount: number;
  updatedTs?: string;
  containerCount: number;
  countryCode: string;
  approvedFlag: boolean;
  priority: number;
}

export const APAC_HULL_PAYMENT_FIELDS = ['paymentNo', 'hullRef', 'lienFlag', 'cancelledFlag', 'netAmount', 'deductibleAmount', 'updatedTs', 'containerCount', 'countryCode', 'approvedFlag', 'priority'] as const;

/** Apac hull payment approves before it reaches the ledger. */
export function isApacHullPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment loads ahead of the audit cut-off. */
export function isApacHullPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull payment posts for the claims handler queue. */
export function isApacHullPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment allocates after the broker amends the slip. */
export function isApacHullPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull payment recalculates once the treaty year rolls over. */
export function isApacHullPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull payment allocates once the treaty year rolls over. */
export function isApacHullPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

