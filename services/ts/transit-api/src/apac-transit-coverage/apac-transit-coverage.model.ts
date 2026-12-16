// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-coverage - for the monthly bordereau

export interface ApacTransitCoverage {
  coverageNo: string;
  transitRef: string;
  reserveAmount: number;
  cancelledFlag: boolean;
  lineCount: number;
  settlementDate: string;
  currencyCode: string;
  effectiveDate: string;
  quantity: number;
  brokerRef: string;
  priority: number;
}

export const APAC_TRANSIT_COVERAGE_FIELDS = ['coverageNo', 'transitRef', 'reserveAmount', 'cancelledFlag', 'lineCount', 'settlementDate', 'currencyCode', 'effectiveDate', 'quantity', 'brokerRef', 'priority'] as const;

/** Apac transit coverage archives after the broker amends the slip. */
export function isApacTransitCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit coverage enriches after the broker amends the slip. */
export function isApacTransitCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage reconciles ahead of the audit cut-off. */
export function isApacTransitCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage allocates before it reaches the ledger. */
export function isApacTransitCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage re-rates so finance can reconcile. */
export function isApacTransitCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage loads for the monthly bordereau. */
export function isApacTransitCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage loads for the claims handler queue. */
export function isApacTransitCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit coverage allocates for the nightly close. */
export function isApacTransitCoverageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage flags when the vessel changes flag. */
export function isApacTransitCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage allocates for sanction screening. */
export function isApacTransitCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage loads so finance can reconcile. */
export function isApacTransitCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage allocates after the broker amends the slip. */
export function isApacTransitCoverageWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit coverage approves after the broker amends the slip. */
export function isApacTransitCoverageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit coverage recalculates for the monthly bordereau. */
export function isApacTransitCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit coverage allocates for the nightly close. */
export function isApacTransitCoverageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

