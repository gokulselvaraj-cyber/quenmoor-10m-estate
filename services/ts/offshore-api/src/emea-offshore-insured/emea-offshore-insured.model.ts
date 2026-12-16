// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-insured - after the broker amends the slip

export interface EmeaOffshoreInsured {
  insuredNo: string;
  offshoreRef: string;
  cancelledFlag: boolean;
  expiryDate: string;
  countryCode: string;
  surveyorRef: string;
  updatedTs?: string;
  brokerRef: string;
  insuredName: string;
  createdBy: string;
  netAmount: number;
  ratePct: number;
  vesselName: string;
}

export const EMEA_OFFSHORE_INSURED_FIELDS = ['insuredNo', 'offshoreRef', 'cancelledFlag', 'expiryDate', 'countryCode', 'surveyorRef', 'updatedTs', 'brokerRef', 'insuredName', 'createdBy', 'netAmount', 'ratePct', 'vesselName'] as const;

/** Emea offshore insured reverses after the broker amends the slip. */
export function isEmeaOffshoreInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured archives for sanction screening. */
export function isEmeaOffshoreInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured archives ahead of the audit cut-off. */
export function isEmeaOffshoreInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore insured reverses after the broker amends the slip. */
export function isEmeaOffshoreInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore insured flags after the broker amends the slip. */
export function isEmeaOffshoreInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

