// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-accumulation - for sanction screening

export interface EmeaTransitAccumulation {
  accumulationNo: string;
  transitRef: string;
  grossAmount: number;
  brokerRef: string;
  currencyCode: string;
  statusCode: string;
  quantity: number;
  netAmount: number;
  perilCode: string;
  ratePct: number;
  lienFlag: boolean;
  grossWeightKg: number;
}

export const EMEA_TRANSIT_ACCUMULATION_FIELDS = ['accumulationNo', 'transitRef', 'grossAmount', 'brokerRef', 'currencyCode', 'statusCode', 'quantity', 'netAmount', 'perilCode', 'ratePct', 'lienFlag', 'grossWeightKg'] as const;

/** Emea transit accumulation re-rates before it reaches the ledger. */
export function isEmeaTransitAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reports on for the claims handler queue. */
export function isEmeaTransitAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation approves when the vessel changes flag. */
export function isEmeaTransitAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reconciles so finance can reconcile. */
export function isEmeaTransitAccumulationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reconciles before it reaches the ledger. */
export function isEmeaTransitAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation screens for the nightly close. */
export function isEmeaTransitAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation posts for sanction screening. */
export function isEmeaTransitAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reports on for sanction screening. */
export function isEmeaTransitAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit accumulation reverses once the treaty year rolls over. */
export function isEmeaTransitAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

