// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-coverage - for the claims handler queue

export interface ApacMarineCoverage {
  coverageNo: string;
  marineRef: string;
  settlementDate: string;
  insuredName: string;
  portOfDischarge: string;
  grossWeightKg: number;
  sumInsured: number;
  portOfLoading: string;
  vesselName: string;
}

export const APAC_MARINE_COVERAGE_FIELDS = ['coverageNo', 'marineRef', 'settlementDate', 'insuredName', 'portOfDischarge', 'grossWeightKg', 'sumInsured', 'portOfLoading', 'vesselName'] as const;

/** Apac marine coverage allocates for the monthly bordereau. */
export function isApacMarineCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine coverage validates when the surveyor report arrives. */
export function isApacMarineCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine coverage reverses for the quarter-end accrual. */
export function isApacMarineCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

