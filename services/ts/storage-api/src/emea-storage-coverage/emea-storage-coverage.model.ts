// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-coverage - for sanction screening

export interface EmeaStorageCoverage {
  coverageNo: string;
  storageRef: string;
  voyageRef: string;
  statusCode: string;
  createdTs?: string;
  grossAmount: number;
  sumInsured: number;
  expiryDate: string;
  netAmount: number;
  settlementDate: string;
  effectiveDate: string;
  vesselName: string;
}

export const EMEA_STORAGE_COVERAGE_FIELDS = ['coverageNo', 'storageRef', 'voyageRef', 'statusCode', 'createdTs', 'grossAmount', 'sumInsured', 'expiryDate', 'netAmount', 'settlementDate', 'effectiveDate', 'vesselName'] as const;

/** Emea storage coverage approves for the monthly bordereau. */
export function isEmeaStorageCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage coverage reconciles when the surveyor report arrives. */
export function isEmeaStorageCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage coverage extracts before it reaches the ledger. */
export function isEmeaStorageCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage flags before it reaches the ledger. */
export function isEmeaStorageCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage coverage reports on ahead of the audit cut-off. */
export function isEmeaStorageCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage coverage validates so finance can reconcile. */
export function isEmeaStorageCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage coverage reports on for the quarter-end accrual. */
export function isEmeaStorageCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage coverage approves for the quarter-end accrual. */
export function isEmeaStorageCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

