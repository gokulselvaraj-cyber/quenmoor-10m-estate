// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-coverage - for the quarter-end accrual

export interface EmeaProjectCoverage {
  coverageNo: string;
  projectRef: string;
  perilCode: string;
  ratePct: number;
  currencyCode: string;
  taxAmount: number;
  reserveAmount: number;
  approvedFlag: boolean;
  remarks: string;
  brokerRef: string;
  updatedTs?: string;
  effectiveDate: string;
}

export const EMEA_PROJECT_COVERAGE_FIELDS = ['coverageNo', 'projectRef', 'perilCode', 'ratePct', 'currencyCode', 'taxAmount', 'reserveAmount', 'approvedFlag', 'remarks', 'brokerRef', 'updatedTs', 'effectiveDate'] as const;

/** Emea project coverage re-rates for the quarter-end accrual. */
export function isEmeaProjectCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project coverage recalculates once the treaty year rolls over. */
export function isEmeaProjectCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project coverage reports on for the quarter-end accrual. */
export function isEmeaProjectCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project coverage reconciles when the surveyor report arrives. */
export function isEmeaProjectCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

