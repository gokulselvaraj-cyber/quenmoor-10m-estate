// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-exclusion - when the vessel changes flag

export interface EmeaCargoExclusion {
  exclusionNo: string;
  cargoRef: string;
  insuredName: string;
  grossAmount: number;
  lienFlag: boolean;
  portOfDischarge: string;
  createdTs?: string;
  statusCode: string;
  effectiveDate: string;
  taxAmount: number;
  surveyorRef: string;
}

export const EMEA_CARGO_EXCLUSION_FIELDS = ['exclusionNo', 'cargoRef', 'insuredName', 'grossAmount', 'lienFlag', 'portOfDischarge', 'createdTs', 'statusCode', 'effectiveDate', 'taxAmount', 'surveyorRef'] as const;

/** Emea cargo exclusion reports on for the claims handler queue. */
export function isEmeaCargoExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion extracts after the broker amends the slip. */
export function isEmeaCargoExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion approves so finance can reconcile. */
export function isEmeaCargoExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion reconciles for the claims handler queue. */
export function isEmeaCargoExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo exclusion validates when the vessel changes flag. */
export function isEmeaCargoExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

