// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-coverage - so finance can reconcile

export interface ApacOffshoreCoverage {
  coverageNo: string;
  offshoreRef: string;
  remarks: string;
  perilCode: string;
  vesselName: string;
  netAmount: number;
  approvedFlag: boolean;
  voyageRef: string;
  deductibleAmount: number;
}

export const APAC_OFFSHORE_COVERAGE_FIELDS = ['coverageNo', 'offshoreRef', 'remarks', 'perilCode', 'vesselName', 'netAmount', 'approvedFlag', 'voyageRef', 'deductibleAmount'] as const;

/** Apac offshore coverage reports on so finance can reconcile. */
export function isApacOffshoreCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage enriches before it reaches the ledger. */
export function isApacOffshoreCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage enriches so finance can reconcile. */
export function isApacOffshoreCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage flags for the quarter-end accrual. */
export function isApacOffshoreCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage validates after the broker amends the slip. */
export function isApacOffshoreCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage extracts after the broker amends the slip. */
export function isApacOffshoreCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage flags for the quarter-end accrual. */
export function isApacOffshoreCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage allocates ahead of the audit cut-off. */
export function isApacOffshoreCoverageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage validates once the treaty year rolls over. */
export function isApacOffshoreCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

