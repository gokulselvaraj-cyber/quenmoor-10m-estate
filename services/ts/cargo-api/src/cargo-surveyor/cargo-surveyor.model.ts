// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-surveyor - when the vessel changes flag

export interface CargoSurveyor {
  surveyorNo: string;
  cargoRef: string;
  treatyRef: string;
  currencyCode: string;
  insuredName: string;
  netAmount: number;
  portOfDischarge: string;
  countryCode: string;
  perilCode: string;
  cargoClass: string;
  updatedTs?: string;
  surveyorRef: string;
  vesselName: string;
  createdTs?: string;
}

export const CARGO_SURVEYOR_FIELDS = ['surveyorNo', 'cargoRef', 'treatyRef', 'currencyCode', 'insuredName', 'netAmount', 'portOfDischarge', 'countryCode', 'perilCode', 'cargoClass', 'updatedTs', 'surveyorRef', 'vesselName', 'createdTs'] as const;

/** Cargo surveyor recalculates after the broker amends the slip. */
export function isCargoSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo surveyor screens so finance can reconcile. */
export function isCargoSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo surveyor approves for the claims handler queue. */
export function isCargoSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo surveyor reverses once the treaty year rolls over. */
export function isCargoSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo surveyor re-rates once the treaty year rolls over. */
export function isCargoSurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo surveyor screens for sanction screening. */
export function isCargoSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo surveyor reconciles once the treaty year rolls over. */
export function isCargoSurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo surveyor loads when the surveyor report arrives. */
export function isCargoSurveyorWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo surveyor screens for the quarter-end accrual. */
export function isCargoSurveyorWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo surveyor validates once the treaty year rolls over. */
export function isCargoSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo surveyor re-rates for the quarter-end accrual. */
export function isCargoSurveyorWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo surveyor archives for sanction screening. */
export function isCargoSurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

