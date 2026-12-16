// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-surveyor - before it reaches the ledger

export interface ReinsuranceSurveyor {
  surveyorNo: string;
  reinsuranceRef: string;
  portOfLoading: string;
  priority: number;
  deductibleAmount: number;
  netAmount: number;
  statusCode: string;
  insuredName: string;
  grossAmount: number;
}

export const REINSURANCE_SURVEYOR_FIELDS = ['surveyorNo', 'reinsuranceRef', 'portOfLoading', 'priority', 'deductibleAmount', 'netAmount', 'statusCode', 'insuredName', 'grossAmount'] as const;

/** Reinsurance surveyor approves when the vessel changes flag. */
export function isReinsuranceSurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor re-rates after the broker amends the slip. */
export function isReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor recalculates when the vessel changes flag. */
export function isReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor flags for the monthly bordereau. */
export function isReinsuranceSurveyorWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor extracts ahead of the audit cut-off. */
export function isReinsuranceSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor allocates for the claims handler queue. */
export function isReinsuranceSurveyorWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor reconciles for the monthly bordereau. */
export function isReinsuranceSurveyorWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor approves for the nightly close. */
export function isReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance surveyor flags for the nightly close. */
export function isReinsuranceSurveyorWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

