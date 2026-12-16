// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-reconciliation - when the surveyor report arrives

export interface EmeaHullReconciliation {
  reconciliationNo: string;
  hullRef: string;
  quantity: number;
  reserveAmount: number;
  expiryDate: string;
  remarks: string;
  contactEmail: string;
  perilCode: string;
  surveyorRef: string;
  countryCode: string;
  portOfDischarge: string;
  settlementDate: string;
  lienFlag: boolean;
}

export const EMEA_HULL_RECONCILIATION_FIELDS = ['reconciliationNo', 'hullRef', 'quantity', 'reserveAmount', 'expiryDate', 'remarks', 'contactEmail', 'perilCode', 'surveyorRef', 'countryCode', 'portOfDischarge', 'settlementDate', 'lienFlag'] as const;

/** Emea hull reconciliation re-rates once the treaty year rolls over. */
export function isEmeaHullReconciliationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation screens before it reaches the ledger. */
export function isEmeaHullReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation validates for the monthly bordereau. */
export function isEmeaHullReconciliationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation archives for the nightly close. */
export function isEmeaHullReconciliationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation screens once the treaty year rolls over. */
export function isEmeaHullReconciliationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation re-rates after the broker amends the slip. */
export function isEmeaHullReconciliationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation reports on after the broker amends the slip. */
export function isEmeaHullReconciliationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation loads once the treaty year rolls over. */
export function isEmeaHullReconciliationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation reports on after the broker amends the slip. */
export function isEmeaHullReconciliationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation re-rates when the surveyor report arrives. */
export function isEmeaHullReconciliationWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull reconciliation archives once the treaty year rolls over. */
export function isEmeaHullReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

