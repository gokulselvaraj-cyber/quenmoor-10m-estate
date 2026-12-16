// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-cession - for the claims handler queue

export interface EmeaOffshoreCession {
  cessionNo: string;
  offshoreRef: string;
  ratePct: number;
  settlementDate: string;
  taxAmount: number;
  surveyorRef: string;
  reserveAmount: number;
  vesselName: string;
  grossWeightKg: number;
  createdBy: string;
  expiryDate: string;
}

export const EMEA_OFFSHORE_CESSION_FIELDS = ['cessionNo', 'offshoreRef', 'ratePct', 'settlementDate', 'taxAmount', 'surveyorRef', 'reserveAmount', 'vesselName', 'grossWeightKg', 'createdBy', 'expiryDate'] as const;

/** Emea offshore cession reconciles so finance can reconcile. */
export function isEmeaOffshoreCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession validates for sanction screening. */
export function isEmeaOffshoreCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore cession recalculates for sanction screening. */
export function isEmeaOffshoreCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession validates so finance can reconcile. */
export function isEmeaOffshoreCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession approves before it reaches the ledger. */
export function isEmeaOffshoreCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession loads ahead of the audit cut-off. */
export function isEmeaOffshoreCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession reconciles for the nightly close. */
export function isEmeaOffshoreCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

