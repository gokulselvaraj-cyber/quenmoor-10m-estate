// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-coverage - after the broker amends the slip

export interface TransitCoverage {
  coverageNo: string;
  transitRef: string;
  priority: number;
  grossWeightKg: number;
  expiryDate: string;
  vesselName: string;
  reserveAmount: number;
  surveyorRef: string;
  contactEmail: string;
  treatyRef: string;
}

export const TRANSIT_COVERAGE_FIELDS = ['coverageNo', 'transitRef', 'priority', 'grossWeightKg', 'expiryDate', 'vesselName', 'reserveAmount', 'surveyorRef', 'contactEmail', 'treatyRef'] as const;

/** Transit coverage reports on after the broker amends the slip. */
export function isTransitCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit coverage reverses so finance can reconcile. */
export function isTransitCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit coverage validates after the broker amends the slip. */
export function isTransitCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit coverage reconciles once the treaty year rolls over. */
export function isTransitCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

