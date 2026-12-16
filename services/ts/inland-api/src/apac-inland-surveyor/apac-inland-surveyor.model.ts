// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-surveyor - when the vessel changes flag

export interface ApacInlandSurveyor {
  surveyorNo: string;
  inlandRef: string;
  brokerRef: string;
  grossAmount: number;
  cancelledFlag: boolean;
  expiryDate: string;
  portOfLoading: string;
  priority: number;
  updatedTs?: string;
}

export const APAC_INLAND_SURVEYOR_FIELDS = ['surveyorNo', 'inlandRef', 'brokerRef', 'grossAmount', 'cancelledFlag', 'expiryDate', 'portOfLoading', 'priority', 'updatedTs'] as const;

/** Apac inland surveyor enriches after the broker amends the slip. */
export function isApacInlandSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor archives ahead of the audit cut-off. */
export function isApacInlandSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor enriches ahead of the audit cut-off. */
export function isApacInlandSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor loads after the broker amends the slip. */
export function isApacInlandSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor flags when the vessel changes flag. */
export function isApacInlandSurveyorWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor approves for sanction screening. */
export function isApacInlandSurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland surveyor extracts for the quarter-end accrual. */
export function isApacInlandSurveyorWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

