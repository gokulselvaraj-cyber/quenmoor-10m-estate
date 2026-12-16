// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-payment - when the vessel changes flag

export interface EmeaHullPayment {
  paymentNo: string;
  hullRef: string;
  countryCode: string;
  createdBy: string;
  cargoClass: string;
  containerCount: number;
  taxAmount: number;
  perilCode: string;
  grossWeightKg: number;
  brokerRef: string;
  quantity: number;
  deductibleAmount: number;
  priority: number;
  vesselName: string;
}

export const EMEA_HULL_PAYMENT_FIELDS = ['paymentNo', 'hullRef', 'countryCode', 'createdBy', 'cargoClass', 'containerCount', 'taxAmount', 'perilCode', 'grossWeightKg', 'brokerRef', 'quantity', 'deductibleAmount', 'priority', 'vesselName'] as const;

/** Emea hull payment reverses after the broker amends the slip. */
export function isEmeaHullPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull payment extracts ahead of the audit cut-off. */
export function isEmeaHullPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment reconciles so finance can reconcile. */
export function isEmeaHullPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

