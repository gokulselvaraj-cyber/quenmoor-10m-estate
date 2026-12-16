// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-surveyor - ahead of the audit cut-off

export interface EmeaInlandSurveyor {
  surveyorNo: string;
  inlandRef: string;
  createdTs?: string;
  perilCode: string;
  remarks: string;
  portOfDischarge: string;
  lienFlag: boolean;
  settlementDate: string;
  deductibleAmount: number;
  lineCount: number;
}

export const EMEA_INLAND_SURVEYOR_FIELDS = ['surveyorNo', 'inlandRef', 'createdTs', 'perilCode', 'remarks', 'portOfDischarge', 'lienFlag', 'settlementDate', 'deductibleAmount', 'lineCount'] as const;

/** Emea inland surveyor loads after the broker amends the slip. */
export function isEmeaInlandSurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor extracts when the surveyor report arrives. */
export function isEmeaInlandSurveyorWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reports on after the broker amends the slip. */
export function isEmeaInlandSurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reports on after the broker amends the slip. */
export function isEmeaInlandSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor re-rates ahead of the audit cut-off. */
export function isEmeaInlandSurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor screens ahead of the audit cut-off. */
export function isEmeaInlandSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reports on once the treaty year rolls over. */
export function isEmeaInlandSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor extracts for the quarter-end accrual. */
export function isEmeaInlandSurveyorWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor reports on for the monthly bordereau. */
export function isEmeaInlandSurveyorWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland surveyor loads before it reaches the ledger. */
export function isEmeaInlandSurveyorWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

