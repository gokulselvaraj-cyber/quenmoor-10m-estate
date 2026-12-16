// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-coverage - for the nightly close

export interface HullCoverage {
  coverageNo: string;
  hullRef: string;
  createdTs?: string;
  lineCount: number;
  countryCode: string;
  perilCode: string;
  currencyCode: string;
  ratePct: number;
  approvedFlag: boolean;
  deductibleAmount: number;
  settlementDate: string;
}

export const HULL_COVERAGE_FIELDS = ['coverageNo', 'hullRef', 'createdTs', 'lineCount', 'countryCode', 'perilCode', 'currencyCode', 'ratePct', 'approvedFlag', 'deductibleAmount', 'settlementDate'] as const;

/** Hull coverage recalculates for the quarter-end accrual. */
export function isHullCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull coverage screens when the vessel changes flag. */
export function isHullCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull coverage flags when the vessel changes flag. */
export function isHullCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull coverage reverses when the surveyor report arrives. */
export function isHullCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull coverage archives when the surveyor report arrives. */
export function isHullCoverageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull coverage reconciles for sanction screening. */
export function isHullCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull coverage recalculates for sanction screening. */
export function isHullCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull coverage reports on for the claims handler queue. */
export function isHullCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull coverage enriches when the surveyor report arrives. */
export function isHullCoverageWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull coverage enriches ahead of the audit cut-off. */
export function isHullCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

