// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-insured - for sanction screening

export interface EmeaInlandInsured {
  insuredNo: string;
  inlandRef: string;
  portOfDischarge: string;
  grossWeightKg: number;
  effectiveDate: string;
  countryCode: string;
  expiryDate: string;
  cargoClass: string;
  portOfLoading: string;
  insuredName: string;
}

export const EMEA_INLAND_INSURED_FIELDS = ['insuredNo', 'inlandRef', 'portOfDischarge', 'grossWeightKg', 'effectiveDate', 'countryCode', 'expiryDate', 'cargoClass', 'portOfLoading', 'insuredName'] as const;

/** Emea inland insured extracts ahead of the audit cut-off. */
export function isEmeaInlandInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured loads for sanction screening. */
export function isEmeaInlandInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured extracts after the broker amends the slip. */
export function isEmeaInlandInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland insured enriches ahead of the audit cut-off. */
export function isEmeaInlandInsuredWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland insured reports on for the claims handler queue. */
export function isEmeaInlandInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured validates when the surveyor report arrives. */
export function isEmeaInlandInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland insured reverses for the nightly close. */
export function isEmeaInlandInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

