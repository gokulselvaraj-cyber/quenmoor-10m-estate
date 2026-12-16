// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-coverage - before it reaches the ledger

export interface InlandCoverage {
  coverageNo: string;
  inlandRef: string;
  expiryDate: string;
  settlementDate: string;
  updatedTs?: string;
  createdBy: string;
  perilCode: string;
  approvedFlag: boolean;
  taxAmount: number;
  priority: number;
  insuredName: string;
  vesselName: string;
}

export const INLAND_COVERAGE_FIELDS = ['coverageNo', 'inlandRef', 'expiryDate', 'settlementDate', 'updatedTs', 'createdBy', 'perilCode', 'approvedFlag', 'taxAmount', 'priority', 'insuredName', 'vesselName'] as const;

/** Inland coverage reverses once the treaty year rolls over. */
export function isInlandCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland coverage enriches for the quarter-end accrual. */
export function isInlandCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland coverage validates once the treaty year rolls over. */
export function isInlandCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland coverage screens so finance can reconcile. */
export function isInlandCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

