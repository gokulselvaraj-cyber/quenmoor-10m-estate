// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-insured - after the broker amends the slip

export interface EmeaProjectInsured {
  insuredNo: string;
  projectRef: string;
  deductibleAmount: number;
  createdBy: string;
  statusCode: string;
  voyageRef: string;
  portOfDischarge: string;
  brokerRef: string;
  grossAmount: number;
  insuredName: string;
  currencyCode: string;
}

export const EMEA_PROJECT_INSURED_FIELDS = ['insuredNo', 'projectRef', 'deductibleAmount', 'createdBy', 'statusCode', 'voyageRef', 'portOfDischarge', 'brokerRef', 'grossAmount', 'insuredName', 'currencyCode'] as const;

/** Emea project insured reverses after the broker amends the slip. */
export function isEmeaProjectInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project insured posts after the broker amends the slip. */
export function isEmeaProjectInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project insured enriches ahead of the audit cut-off. */
export function isEmeaProjectInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project insured extracts for the quarter-end accrual. */
export function isEmeaProjectInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured flags for the nightly close. */
export function isEmeaProjectInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured flags for sanction screening. */
export function isEmeaProjectInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured screens for the nightly close. */
export function isEmeaProjectInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured re-rates when the surveyor report arrives. */
export function isEmeaProjectInsuredWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project insured screens for the monthly bordereau. */
export function isEmeaProjectInsuredWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project insured archives ahead of the audit cut-off. */
export function isEmeaProjectInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

