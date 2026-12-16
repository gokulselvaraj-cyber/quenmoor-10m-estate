// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-surveyor - when the surveyor report arrives

export interface TransitSurveyor {
  surveyorNo: string;
  transitRef: string;
  deductibleAmount: number;
  ratePct: number;
  grossAmount: number;
  approvedFlag: boolean;
  perilCode: string;
  lineCount: number;
  countryCode: string;
}

export const TRANSIT_SURVEYOR_FIELDS = ['surveyorNo', 'transitRef', 'deductibleAmount', 'ratePct', 'grossAmount', 'approvedFlag', 'perilCode', 'lineCount', 'countryCode'] as const;

/** Transit surveyor flags for the claims handler queue. */
export function isTransitSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor validates once the treaty year rolls over. */
export function isTransitSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor extracts once the treaty year rolls over. */
export function isTransitSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit surveyor approves ahead of the audit cut-off. */
export function isTransitSurveyorWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit surveyor flags for the quarter-end accrual. */
export function isTransitSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit surveyor approves before it reaches the ledger. */
export function isTransitSurveyorWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor flags before it reaches the ledger. */
export function isTransitSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor enriches after the broker amends the slip. */
export function isTransitSurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit surveyor re-rates for sanction screening. */
export function isTransitSurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor reverses ahead of the audit cut-off. */
export function isTransitSurveyorWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit surveyor allocates for the monthly bordereau. */
export function isTransitSurveyorWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor enriches for sanction screening. */
export function isTransitSurveyorWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit surveyor re-rates after the broker amends the slip. */
export function isTransitSurveyorWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit surveyor archives when the surveyor report arrives. */
export function isTransitSurveyorWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit surveyor allocates ahead of the audit cut-off. */
export function isTransitSurveyorWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

