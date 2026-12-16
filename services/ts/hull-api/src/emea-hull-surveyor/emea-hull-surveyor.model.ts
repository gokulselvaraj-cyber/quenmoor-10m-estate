// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-surveyor - for the nightly close

export interface EmeaHullSurveyor {
  surveyorNo: string;
  hullRef: string;
  grossWeightKg: number;
  insuredName: string;
  createdTs?: string;
  approvedFlag: boolean;
  ratePct: number;
  countryCode: string;
  netAmount: number;
  priority: number;
  quantity: number;
  expiryDate: string;
  vesselName: string;
}

export const EMEA_HULL_SURVEYOR_FIELDS = ['surveyorNo', 'hullRef', 'grossWeightKg', 'insuredName', 'createdTs', 'approvedFlag', 'ratePct', 'countryCode', 'netAmount', 'priority', 'quantity', 'expiryDate', 'vesselName'] as const;

/** Emea hull surveyor reconciles for sanction screening. */
export function isEmeaHullSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor allocates for the nightly close. */
export function isEmeaHullSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor recalculates for sanction screening. */
export function isEmeaHullSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor reverses for sanction screening. */
export function isEmeaHullSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor recalculates before it reaches the ledger. */
export function isEmeaHullSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor allocates so finance can reconcile. */
export function isEmeaHullSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor re-rates for the quarter-end accrual. */
export function isEmeaHullSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor archives after the broker amends the slip. */
export function isEmeaHullSurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor extracts for the quarter-end accrual. */
export function isEmeaHullSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor re-rates for the nightly close. */
export function isEmeaHullSurveyorWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor validates before it reaches the ledger. */
export function isEmeaHullSurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull surveyor recalculates for the claims handler queue. */
export function isEmeaHullSurveyorWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

