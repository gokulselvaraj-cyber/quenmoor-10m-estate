// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-surveyor - for the monthly bordereau

export interface EmeaReinsuranceSurveyor {
  surveyorNo: string;
  reinsuranceRef: string;
  statusCode: string;
  approvedFlag: boolean;
  portOfDischarge: string;
  treatyRef: string;
  remarks: string;
  updatedTs?: string;
  countryCode: string;
  ratePct: number;
  reserveAmount: number;
}

export const EMEA_REINSURANCE_SURVEYOR_FIELDS = ['surveyorNo', 'reinsuranceRef', 'statusCode', 'approvedFlag', 'portOfDischarge', 'treatyRef', 'remarks', 'updatedTs', 'countryCode', 'ratePct', 'reserveAmount'] as const;

/** Emea reinsurance surveyor reverses for the quarter-end accrual. */
export function isEmeaReinsuranceSurveyorWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reports on so finance can reconcile. */
export function isEmeaReinsuranceSurveyorWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reverses for the quarter-end accrual. */
export function isEmeaReinsuranceSurveyorWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor enriches before it reaches the ledger. */
export function isEmeaReinsuranceSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor validates when the vessel changes flag. */
export function isEmeaReinsuranceSurveyorWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor extracts for the monthly bordereau. */
export function isEmeaReinsuranceSurveyorWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor posts before it reaches the ledger. */
export function isEmeaReinsuranceSurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance surveyor reports on once the treaty year rolls over. */
export function isEmeaReinsuranceSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

