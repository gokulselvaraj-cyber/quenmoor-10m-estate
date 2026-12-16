// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-port - after the broker amends the slip

export interface EmeaHullPort {
  portNo: string;
  hullRef: string;
  reserveAmount: number;
  containerCount: number;
  grossAmount: number;
  lienFlag: boolean;
  updatedTs?: string;
  portOfLoading: string;
  insuredName: string;
  currencyCode: string;
  deductibleAmount: number;
  countryCode: string;
  cargoClass: string;
}

export const EMEA_HULL_PORT_FIELDS = ['portNo', 'hullRef', 'reserveAmount', 'containerCount', 'grossAmount', 'lienFlag', 'updatedTs', 'portOfLoading', 'insuredName', 'currencyCode', 'deductibleAmount', 'countryCode', 'cargoClass'] as const;

/** Emea hull port archives for the claims handler queue. */
export function isEmeaHullPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull port extracts before it reaches the ledger. */
export function isEmeaHullPortWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull port reverses when the surveyor report arrives. */
export function isEmeaHullPortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull port re-rates for sanction screening. */
export function isEmeaHullPortWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull port screens so finance can reconcile. */
export function isEmeaHullPortWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull port flags once the treaty year rolls over. */
export function isEmeaHullPortWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

