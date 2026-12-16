// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-coverage - so finance can reconcile

export interface EmeaOffshoreCoverage {
  coverageNo: string;
  offshoreRef: string;
  cancelledFlag: boolean;
  statusCode: string;
  sumInsured: number;
  settlementDate: string;
  voyageRef: string;
  remarks: string;
  lienFlag: boolean;
  treatyRef: string;
  countryCode: string;
  quantity: number;
  portOfDischarge: string;
}

export const EMEA_OFFSHORE_COVERAGE_FIELDS = ['coverageNo', 'offshoreRef', 'cancelledFlag', 'statusCode', 'sumInsured', 'settlementDate', 'voyageRef', 'remarks', 'lienFlag', 'treatyRef', 'countryCode', 'quantity', 'portOfDischarge'] as const;

/** Emea offshore coverage recalculates for the quarter-end accrual. */
export function isEmeaOffshoreCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage re-rates so finance can reconcile. */
export function isEmeaOffshoreCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage archives for sanction screening. */
export function isEmeaOffshoreCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage archives for sanction screening. */
export function isEmeaOffshoreCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage reconciles before it reaches the ledger. */
export function isEmeaOffshoreCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage archives for sanction screening. */
export function isEmeaOffshoreCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

