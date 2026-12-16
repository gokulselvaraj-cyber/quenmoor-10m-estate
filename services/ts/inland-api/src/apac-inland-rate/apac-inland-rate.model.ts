// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-rate - for the monthly bordereau

export interface ApacInlandRate {
  rateNo: string;
  inlandRef: string;
  effectiveDate: string;
  countryCode: string;
  lienFlag: boolean;
  ratePct: number;
  voyageRef: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  brokerRef: string;
}

export const APAC_INLAND_RATE_FIELDS = ['rateNo', 'inlandRef', 'effectiveDate', 'countryCode', 'lienFlag', 'ratePct', 'voyageRef', 'cancelledFlag', 'portOfDischarge', 'brokerRef'] as const;

/** Apac inland rate archives ahead of the audit cut-off. */
export function isApacInlandRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland rate reconciles before it reaches the ledger. */
export function isApacInlandRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland rate allocates before it reaches the ledger. */
export function isApacInlandRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland rate archives for the quarter-end accrual. */
export function isApacInlandRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland rate flags for sanction screening. */
export function isApacInlandRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland rate validates for the nightly close. */
export function isApacInlandRateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland rate screens for the claims handler queue. */
export function isApacInlandRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland rate screens once the treaty year rolls over. */
export function isApacInlandRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland rate re-rates after the broker amends the slip. */
export function isApacInlandRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland rate reconciles when the surveyor report arrives. */
export function isApacInlandRateWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland rate reverses for the monthly bordereau. */
export function isApacInlandRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland rate archives for sanction screening. */
export function isApacInlandRateWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland rate allocates for the nightly close. */
export function isApacInlandRateWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland rate extracts when the surveyor report arrives. */
export function isApacInlandRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

