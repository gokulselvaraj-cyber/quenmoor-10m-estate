// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-cession - for the claims handler queue

export interface EmeaHullCession {
  cessionNo: string;
  hullRef: string;
  currencyCode: string;
  deductibleAmount: number;
  brokerRef: string;
  grossAmount: number;
  reserveAmount: number;
  containerCount: number;
  treatyRef: string;
}

export const EMEA_HULL_CESSION_FIELDS = ['cessionNo', 'hullRef', 'currencyCode', 'deductibleAmount', 'brokerRef', 'grossAmount', 'reserveAmount', 'containerCount', 'treatyRef'] as const;

/** Emea hull cession reconciles for the nightly close. */
export function isEmeaHullCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession enriches for sanction screening. */
export function isEmeaHullCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession approves when the surveyor report arrives. */
export function isEmeaHullCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cession allocates before it reaches the ledger. */
export function isEmeaHullCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cession reports on for sanction screening. */
export function isEmeaHullCessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cession allocates before it reaches the ledger. */
export function isEmeaHullCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

