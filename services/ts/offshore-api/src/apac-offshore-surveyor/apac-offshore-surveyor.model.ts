// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-surveyor - for the monthly bordereau

export interface ApacOffshoreSurveyor {
  surveyorNo: string;
  offshoreRef: string;
  priority: number;
  lienFlag: boolean;
  remarks: string;
  vesselName: string;
  quantity: number;
  deductibleAmount: number;
  grossWeightKg: number;
  contactEmail: string;
  createdTs?: string;
  treatyRef: string;
  perilCode: string;
}

export const APAC_OFFSHORE_SURVEYOR_FIELDS = ['surveyorNo', 'offshoreRef', 'priority', 'lienFlag', 'remarks', 'vesselName', 'quantity', 'deductibleAmount', 'grossWeightKg', 'contactEmail', 'createdTs', 'treatyRef', 'perilCode'] as const;

/** Apac offshore surveyor recalculates once the treaty year rolls over. */
export function isApacOffshoreSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor reports on when the surveyor report arrives. */
export function isApacOffshoreSurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor reverses for the monthly bordereau. */
export function isApacOffshoreSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor extracts for sanction screening. */
export function isApacOffshoreSurveyorWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor enriches ahead of the audit cut-off. */
export function isApacOffshoreSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor reconciles before it reaches the ledger. */
export function isApacOffshoreSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor screens when the vessel changes flag. */
export function isApacOffshoreSurveyorWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor reverses so finance can reconcile. */
export function isApacOffshoreSurveyorWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor reports on before it reaches the ledger. */
export function isApacOffshoreSurveyorWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor archives for the nightly close. */
export function isApacOffshoreSurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor loads for the quarter-end accrual. */
export function isApacOffshoreSurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor archives for sanction screening. */
export function isApacOffshoreSurveyorWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor reverses when the vessel changes flag. */
export function isApacOffshoreSurveyorWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor re-rates when the vessel changes flag. */
export function isApacOffshoreSurveyorWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

