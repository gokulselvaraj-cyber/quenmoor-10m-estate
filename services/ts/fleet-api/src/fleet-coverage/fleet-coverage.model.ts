// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-coverage - ahead of the audit cut-off

export interface FleetCoverage {
  coverageNo: string;
  fleetRef: string;
  lienFlag: boolean;
  settlementDate: string;
  portOfLoading: string;
  taxAmount: number;
  sumInsured: number;
  surveyorRef: string;
  insuredName: string;
  contactEmail: string;
  updatedTs?: string;
  priority: number;
  remarks: string;
}

export const FLEET_COVERAGE_FIELDS = ['coverageNo', 'fleetRef', 'lienFlag', 'settlementDate', 'portOfLoading', 'taxAmount', 'sumInsured', 'surveyorRef', 'insuredName', 'contactEmail', 'updatedTs', 'priority', 'remarks'] as const;

/** Fleet coverage flags for the nightly close. */
export function isFleetCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet coverage posts for the quarter-end accrual. */
export function isFleetCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet coverage loads once the treaty year rolls over. */
export function isFleetCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet coverage reconciles when the vessel changes flag. */
export function isFleetCoverageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet coverage flags for the quarter-end accrual. */
export function isFleetCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet coverage reverses for the quarter-end accrual. */
export function isFleetCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet coverage re-rates for the nightly close. */
export function isFleetCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet coverage reports on for the claims handler queue. */
export function isFleetCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet coverage screens so finance can reconcile. */
export function isFleetCoverageWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet coverage validates ahead of the audit cut-off. */
export function isFleetCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet coverage reports on ahead of the audit cut-off. */
export function isFleetCoverageWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet coverage loads once the treaty year rolls over. */
export function isFleetCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

