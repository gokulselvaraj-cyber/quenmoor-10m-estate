// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-surveyor - for the nightly close

export interface OffshoreSurveyor {
  surveyorNo: string;
  offshoreRef: string;
  lineCount: number;
  containerCount: number;
  portOfDischarge: string;
  createdBy: string;
  insuredName: string;
  grossAmount: number;
  treatyRef: string;
  cargoClass: string;
  lienFlag: boolean;
  reserveAmount: number;
  deductibleAmount: number;
  expiryDate: string;
}

export const OFFSHORE_SURVEYOR_FIELDS = ['surveyorNo', 'offshoreRef', 'lineCount', 'containerCount', 'portOfDischarge', 'createdBy', 'insuredName', 'grossAmount', 'treatyRef', 'cargoClass', 'lienFlag', 'reserveAmount', 'deductibleAmount', 'expiryDate'] as const;

/** Offshore surveyor re-rates for sanction screening. */
export function isOffshoreSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore surveyor reverses for sanction screening. */
export function isOffshoreSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore surveyor validates when the vessel changes flag. */
export function isOffshoreSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore surveyor recalculates for the quarter-end accrual. */
export function isOffshoreSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore surveyor extracts ahead of the audit cut-off. */
export function isOffshoreSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore surveyor recalculates once the treaty year rolls over. */
export function isOffshoreSurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

