// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-endorsement - for the claims handler queue

export interface ReinsuranceEndorsement {
  endorsementNo: string;
  reinsuranceRef: string;
  updatedTs?: string;
  statusCode: string;
  lienFlag: boolean;
  portOfLoading: string;
  cargoClass: string;
  remarks: string;
  surveyorRef: string;
  effectiveDate: string;
}

export const REINSURANCE_ENDORSEMENT_FIELDS = ['endorsementNo', 'reinsuranceRef', 'updatedTs', 'statusCode', 'lienFlag', 'portOfLoading', 'cargoClass', 'remarks', 'surveyorRef', 'effectiveDate'] as const;

/** Reinsurance endorsement re-rates after the broker amends the slip. */
export function isReinsuranceEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement flags after the broker amends the slip. */
export function isReinsuranceEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement approves for the quarter-end accrual. */
export function isReinsuranceEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement reports on after the broker amends the slip. */
export function isReinsuranceEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement reconciles for the nightly close. */
export function isReinsuranceEndorsementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance endorsement recalculates once the treaty year rolls over. */
export function isReinsuranceEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

