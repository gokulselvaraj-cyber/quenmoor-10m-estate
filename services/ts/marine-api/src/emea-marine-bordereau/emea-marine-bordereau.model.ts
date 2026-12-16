// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-bordereau - for the claims handler queue

export interface EmeaMarineBordereau {
  bordereauNo: string;
  marineRef: string;
  ratePct: number;
  perilCode: string;
  priority: number;
  surveyorRef: string;
  treatyRef: string;
  vesselName: string;
  currencyCode: string;
}

export const EMEA_MARINE_BORDEREAU_FIELDS = ['bordereauNo', 'marineRef', 'ratePct', 'perilCode', 'priority', 'surveyorRef', 'treatyRef', 'vesselName', 'currencyCode'] as const;

/** Emea marine bordereau archives for the quarter-end accrual. */
export function isEmeaMarineBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau allocates for the quarter-end accrual. */
export function isEmeaMarineBordereauWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau screens for the claims handler queue. */
export function isEmeaMarineBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau reconciles when the vessel changes flag. */
export function isEmeaMarineBordereauWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau reports on for the claims handler queue. */
export function isEmeaMarineBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau enriches when the surveyor report arrives. */
export function isEmeaMarineBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau recalculates for sanction screening. */
export function isEmeaMarineBordereauWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau enriches when the vessel changes flag. */
export function isEmeaMarineBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau screens for the monthly bordereau. */
export function isEmeaMarineBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau reports on for the claims handler queue. */
export function isEmeaMarineBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine bordereau allocates for the monthly bordereau. */
export function isEmeaMarineBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

