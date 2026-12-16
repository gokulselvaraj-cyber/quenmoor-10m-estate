// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-adjuster - for the nightly close

export interface EmeaLiabilityAdjuster {
  adjusterNo: string;
  liabilityRef: string;
  currencyCode: string;
  createdBy: string;
  settlementDate: string;
  sumInsured: number;
  surveyorRef: string;
  reserveAmount: number;
  grossAmount: number;
  countryCode: string;
  voyageRef: string;
  priority: number;
}

export const EMEA_LIABILITY_ADJUSTER_FIELDS = ['adjusterNo', 'liabilityRef', 'currencyCode', 'createdBy', 'settlementDate', 'sumInsured', 'surveyorRef', 'reserveAmount', 'grossAmount', 'countryCode', 'voyageRef', 'priority'] as const;

/** Emea liability adjuster screens when the surveyor report arrives. */
export function isEmeaLiabilityAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster allocates before it reaches the ledger. */
export function isEmeaLiabilityAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster reverses ahead of the audit cut-off. */
export function isEmeaLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster archives when the surveyor report arrives. */
export function isEmeaLiabilityAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster screens when the surveyor report arrives. */
export function isEmeaLiabilityAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster posts for sanction screening. */
export function isEmeaLiabilityAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster allocates after the broker amends the slip. */
export function isEmeaLiabilityAdjusterWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

