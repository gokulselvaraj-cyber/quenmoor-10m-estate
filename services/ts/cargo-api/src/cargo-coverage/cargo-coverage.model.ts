// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-coverage - for the claims handler queue

export interface CargoCoverage {
  coverageNo: string;
  cargoRef: string;
  contactEmail: string;
  vesselName: string;
  containerCount: number;
  lienFlag: boolean;
  insuredName: string;
  remarks: string;
  grossAmount: number;
  approvedFlag: boolean;
  currencyCode: string;
  createdBy: string;
  expiryDate: string;
}

export const CARGO_COVERAGE_FIELDS = ['coverageNo', 'cargoRef', 'contactEmail', 'vesselName', 'containerCount', 'lienFlag', 'insuredName', 'remarks', 'grossAmount', 'approvedFlag', 'currencyCode', 'createdBy', 'expiryDate'] as const;

/** Cargo coverage screens for the quarter-end accrual. */
export function isCargoCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage enriches for the monthly bordereau. */
export function isCargoCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage screens once the treaty year rolls over. */
export function isCargoCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo coverage reports on for sanction screening. */
export function isCargoCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo coverage enriches for the quarter-end accrual. */
export function isCargoCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo coverage enriches for sanction screening. */
export function isCargoCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

