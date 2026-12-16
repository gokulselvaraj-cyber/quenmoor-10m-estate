// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-surveyor - once the treaty year rolls over

export interface EmeaMarineSurveyor {
  surveyorNo: string;
  marineRef: string;
  currencyCode: string;
  vesselName: string;
  netAmount: number;
  createdBy: string;
  grossWeightKg: number;
  deductibleAmount: number;
  reserveAmount: number;
  settlementDate: string;
  createdTs?: string;
  surveyorRef: string;
}

export const EMEA_MARINE_SURVEYOR_FIELDS = ['surveyorNo', 'marineRef', 'currencyCode', 'vesselName', 'netAmount', 'createdBy', 'grossWeightKg', 'deductibleAmount', 'reserveAmount', 'settlementDate', 'createdTs', 'surveyorRef'] as const;

/** Emea marine surveyor reconciles for the quarter-end accrual. */
export function isEmeaMarineSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor flags for the monthly bordereau. */
export function isEmeaMarineSurveyorWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor reports on when the surveyor report arrives. */
export function isEmeaMarineSurveyorWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor archives so finance can reconcile. */
export function isEmeaMarineSurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor reverses when the surveyor report arrives. */
export function isEmeaMarineSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor loads before it reaches the ledger. */
export function isEmeaMarineSurveyorWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor extracts after the broker amends the slip. */
export function isEmeaMarineSurveyorWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor posts for the nightly close. */
export function isEmeaMarineSurveyorWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor allocates for the monthly bordereau. */
export function isEmeaMarineSurveyorWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor allocates for the claims handler queue. */
export function isEmeaMarineSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor allocates before it reaches the ledger. */
export function isEmeaMarineSurveyorWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor extracts after the broker amends the slip. */
export function isEmeaMarineSurveyorWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor validates so finance can reconcile. */
export function isEmeaMarineSurveyorWithinLimit7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine surveyor reverses when the vessel changes flag. */
export function isEmeaMarineSurveyorWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

