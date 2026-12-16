// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-coverage - when the surveyor report arrives

export interface EmeaHullCoverage {
  coverageNo: string;
  hullRef: string;
  grossAmount: number;
  deductibleAmount: number;
  statusCode: string;
  quantity: number;
  settlementDate: string;
  containerCount: number;
  cargoClass: string;
  createdBy: string;
  priority: number;
  ratePct: number;
  reserveAmount: number;
}

export const EMEA_HULL_COVERAGE_FIELDS = ['coverageNo', 'hullRef', 'grossAmount', 'deductibleAmount', 'statusCode', 'quantity', 'settlementDate', 'containerCount', 'cargoClass', 'createdBy', 'priority', 'ratePct', 'reserveAmount'] as const;

/** Emea hull coverage validates so finance can reconcile. */
export function isEmeaHullCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage validates before it reaches the ledger. */
export function isEmeaHullCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage validates when the surveyor report arrives. */
export function isEmeaHullCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage reports on for the quarter-end accrual. */
export function isEmeaHullCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull coverage reverses for the claims handler queue. */
export function isEmeaHullCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage flags when the surveyor report arrives. */
export function isEmeaHullCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

