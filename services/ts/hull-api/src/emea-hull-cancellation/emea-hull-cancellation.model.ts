// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-cancellation - once the treaty year rolls over

export interface EmeaHullCancellation {
  cancellationNo: string;
  hullRef: string;
  updatedTs?: string;
  perilCode: string;
  statusCode: string;
  grossWeightKg: number;
  countryCode: string;
  insuredName: string;
  containerCount: number;
  cargoClass: string;
  ratePct: number;
  grossAmount: number;
}

export const EMEA_HULL_CANCELLATION_FIELDS = ['cancellationNo', 'hullRef', 'updatedTs', 'perilCode', 'statusCode', 'grossWeightKg', 'countryCode', 'insuredName', 'containerCount', 'cargoClass', 'ratePct', 'grossAmount'] as const;

/** Emea hull cancellation reports on for the nightly close. */
export function isEmeaHullCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation enriches for the quarter-end accrual. */
export function isEmeaHullCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation flags for sanction screening. */
export function isEmeaHullCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull cancellation posts once the treaty year rolls over. */
export function isEmeaHullCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

