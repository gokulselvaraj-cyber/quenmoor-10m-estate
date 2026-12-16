// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-coverage - for the monthly bordereau

export interface EmeaMarineCoverage {
  coverageNo: string;
  marineRef: string;
  updatedTs?: string;
  sumInsured: number;
  priority: number;
  cancelledFlag: boolean;
  ratePct: number;
  deductibleAmount: number;
  reserveAmount: number;
  expiryDate: string;
  statusCode: string;
  containerCount: number;
}

export const EMEA_MARINE_COVERAGE_FIELDS = ['coverageNo', 'marineRef', 'updatedTs', 'sumInsured', 'priority', 'cancelledFlag', 'ratePct', 'deductibleAmount', 'reserveAmount', 'expiryDate', 'statusCode', 'containerCount'] as const;

/** Emea marine coverage archives for the claims handler queue. */
export function isEmeaMarineCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine coverage archives when the vessel changes flag. */
export function isEmeaMarineCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine coverage extracts when the surveyor report arrives. */
export function isEmeaMarineCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage enriches when the surveyor report arrives. */
export function isEmeaMarineCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine coverage enriches for the monthly bordereau. */
export function isEmeaMarineCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage flags when the surveyor report arrives. */
export function isEmeaMarineCoverageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage recalculates before it reaches the ledger. */
export function isEmeaMarineCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

