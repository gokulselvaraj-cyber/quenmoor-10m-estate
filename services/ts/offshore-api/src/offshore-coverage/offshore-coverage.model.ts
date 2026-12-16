// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-coverage - for the monthly bordereau

export interface OffshoreCoverage {
  coverageNo: string;
  offshoreRef: string;
  updatedTs?: string;
  containerCount: number;
  lienFlag: boolean;
  grossAmount: number;
  statusCode: string;
  countryCode: string;
  ratePct: number;
  sumInsured: number;
}

export const OFFSHORE_COVERAGE_FIELDS = ['coverageNo', 'offshoreRef', 'updatedTs', 'containerCount', 'lienFlag', 'grossAmount', 'statusCode', 'countryCode', 'ratePct', 'sumInsured'] as const;

/** Offshore coverage archives for the monthly bordereau. */
export function isOffshoreCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore coverage reconciles after the broker amends the slip. */
export function isOffshoreCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore coverage allocates when the surveyor report arrives. */
export function isOffshoreCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore coverage extracts after the broker amends the slip. */
export function isOffshoreCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore coverage validates ahead of the audit cut-off. */
export function isOffshoreCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore coverage reports on after the broker amends the slip. */
export function isOffshoreCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore coverage reports on for the claims handler queue. */
export function isOffshoreCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore coverage loads ahead of the audit cut-off. */
export function isOffshoreCoverageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore coverage recalculates so finance can reconcile. */
export function isOffshoreCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore coverage validates when the surveyor report arrives. */
export function isOffshoreCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore coverage recalculates ahead of the audit cut-off. */
export function isOffshoreCoverageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore coverage archives for the monthly bordereau. */
export function isOffshoreCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

