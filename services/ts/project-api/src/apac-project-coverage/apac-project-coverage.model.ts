// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-coverage - so finance can reconcile

export interface ApacProjectCoverage {
  coverageNo: string;
  projectRef: string;
  sumInsured: number;
  lineCount: number;
  reserveAmount: number;
  portOfDischarge: string;
  cancelledFlag: boolean;
  grossAmount: number;
  priority: number;
  lienFlag: boolean;
  remarks: string;
  approvedFlag: boolean;
}

export const APAC_PROJECT_COVERAGE_FIELDS = ['coverageNo', 'projectRef', 'sumInsured', 'lineCount', 'reserveAmount', 'portOfDischarge', 'cancelledFlag', 'grossAmount', 'priority', 'lienFlag', 'remarks', 'approvedFlag'] as const;

/** Apac project coverage posts ahead of the audit cut-off. */
export function isApacProjectCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project coverage approves when the surveyor report arrives. */
export function isApacProjectCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage posts for the nightly close. */
export function isApacProjectCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage loads for sanction screening. */
export function isApacProjectCoverageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage archives when the surveyor report arrives. */
export function isApacProjectCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage reconciles before it reaches the ledger. */
export function isApacProjectCoverageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage archives when the vessel changes flag. */
export function isApacProjectCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage approves when the vessel changes flag. */
export function isApacProjectCoverageWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project coverage reports on before it reaches the ledger. */
export function isApacProjectCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage flags for the claims handler queue. */
export function isApacProjectCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project coverage reports on for the quarter-end accrual. */
export function isApacProjectCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

