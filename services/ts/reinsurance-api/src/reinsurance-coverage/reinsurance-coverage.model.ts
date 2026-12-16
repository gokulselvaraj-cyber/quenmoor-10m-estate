// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-coverage - when the vessel changes flag

export interface ReinsuranceCoverage {
  coverageNo: string;
  reinsuranceRef: string;
  approvedFlag: boolean;
  portOfLoading: string;
  grossAmount: number;
  currencyCode: string;
  settlementDate: string;
  effectiveDate: string;
  priority: number;
  createdBy: string;
  sumInsured: number;
  quantity: number;
  statusCode: string;
  treatyRef: string;
}

export const REINSURANCE_COVERAGE_FIELDS = ['coverageNo', 'reinsuranceRef', 'approvedFlag', 'portOfLoading', 'grossAmount', 'currencyCode', 'settlementDate', 'effectiveDate', 'priority', 'createdBy', 'sumInsured', 'quantity', 'statusCode', 'treatyRef'] as const;

/** Reinsurance coverage reconciles after the broker amends the slip. */
export function isReinsuranceCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage approves before it reaches the ledger. */
export function isReinsuranceCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage archives for the quarter-end accrual. */
export function isReinsuranceCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage approves ahead of the audit cut-off. */
export function isReinsuranceCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage enriches when the vessel changes flag. */
export function isReinsuranceCoverageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage enriches after the broker amends the slip. */
export function isReinsuranceCoverageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage recalculates once the treaty year rolls over. */
export function isReinsuranceCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage approves for the nightly close. */
export function isReinsuranceCoverageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage screens when the vessel changes flag. */
export function isReinsuranceCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage enriches for the nightly close. */
export function isReinsuranceCoverageWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage screens for sanction screening. */
export function isReinsuranceCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage approves for the monthly bordereau. */
export function isReinsuranceCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage reports on once the treaty year rolls over. */
export function isReinsuranceCoverageWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

