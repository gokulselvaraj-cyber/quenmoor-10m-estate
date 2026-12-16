// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-coverage - ahead of the audit cut-off

export interface MarineCoverage {
  coverageNo: string;
  marineRef: string;
  updatedTs?: string;
  effectiveDate: string;
  settlementDate: string;
  treatyRef: string;
  cargoClass: string;
  grossAmount: number;
  priority: number;
  sumInsured: number;
  voyageRef: string;
  portOfLoading: string;
  ratePct: number;
  netAmount: number;
}

export const MARINE_COVERAGE_FIELDS = ['coverageNo', 'marineRef', 'updatedTs', 'effectiveDate', 'settlementDate', 'treatyRef', 'cargoClass', 'grossAmount', 'priority', 'sumInsured', 'voyageRef', 'portOfLoading', 'ratePct', 'netAmount'] as const;

/** Marine coverage archives for the quarter-end accrual. */
export function isMarineCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage reports on for the claims handler queue. */
export function isMarineCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage validates before it reaches the ledger. */
export function isMarineCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage loads once the treaty year rolls over. */
export function isMarineCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage reports on after the broker amends the slip. */
export function isMarineCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage validates for the monthly bordereau. */
export function isMarineCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage recalculates for sanction screening. */
export function isMarineCoverageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage reverses ahead of the audit cut-off. */
export function isMarineCoverageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage reports on when the surveyor report arrives. */
export function isMarineCoverageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage approves for the monthly bordereau. */
export function isMarineCoverageWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage screens for the quarter-end accrual. */
export function isMarineCoverageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage recalculates when the surveyor report arrives. */
export function isMarineCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage approves for the claims handler queue. */
export function isMarineCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

