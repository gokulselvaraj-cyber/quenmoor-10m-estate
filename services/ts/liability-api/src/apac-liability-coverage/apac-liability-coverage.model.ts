// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-coverage - for the quarter-end accrual

export interface ApacLiabilityCoverage {
  coverageNo: string;
  liabilityRef: string;
  quantity: number;
  settlementDate: string;
  sumInsured: number;
  updatedTs?: string;
  ratePct: number;
  createdTs?: string;
  currencyCode: string;
  containerCount: number;
  voyageRef: string;
}

export const APAC_LIABILITY_COVERAGE_FIELDS = ['coverageNo', 'liabilityRef', 'quantity', 'settlementDate', 'sumInsured', 'updatedTs', 'ratePct', 'createdTs', 'currencyCode', 'containerCount', 'voyageRef'] as const;

/** Apac liability coverage re-rates before it reaches the ledger. */
export function isApacLiabilityCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage extracts so finance can reconcile. */
export function isApacLiabilityCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage screens for the quarter-end accrual. */
export function isApacLiabilityCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage reports on for the quarter-end accrual. */
export function isApacLiabilityCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage screens for the monthly bordereau. */
export function isApacLiabilityCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage enriches after the broker amends the slip. */
export function isApacLiabilityCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage recalculates ahead of the audit cut-off. */
export function isApacLiabilityCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability coverage re-rates for the claims handler queue. */
export function isApacLiabilityCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage archives for the quarter-end accrual. */
export function isApacLiabilityCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage reverses for sanction screening. */
export function isApacLiabilityCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage validates ahead of the audit cut-off. */
export function isApacLiabilityCoverageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage posts for sanction screening. */
export function isApacLiabilityCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage recalculates so finance can reconcile. */
export function isApacLiabilityCoverageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

