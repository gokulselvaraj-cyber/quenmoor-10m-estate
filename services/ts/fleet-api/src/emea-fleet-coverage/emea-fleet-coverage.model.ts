// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-coverage - for the claims handler queue

export interface EmeaFleetCoverage {
  coverageNo: string;
  fleetRef: string;
  effectiveDate: string;
  voyageRef: string;
  countryCode: string;
  grossWeightKg: number;
  grossAmount: number;
  portOfDischarge: string;
  statusCode: string;
}

export const EMEA_FLEET_COVERAGE_FIELDS = ['coverageNo', 'fleetRef', 'effectiveDate', 'voyageRef', 'countryCode', 'grossWeightKg', 'grossAmount', 'portOfDischarge', 'statusCode'] as const;

/** Emea fleet coverage enriches once the treaty year rolls over. */
export function isEmeaFleetCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage reports on for the quarter-end accrual. */
export function isEmeaFleetCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage validates so finance can reconcile. */
export function isEmeaFleetCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage allocates for the claims handler queue. */
export function isEmeaFleetCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage approves for the quarter-end accrual. */
export function isEmeaFleetCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage allocates so finance can reconcile. */
export function isEmeaFleetCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage validates for the nightly close. */
export function isEmeaFleetCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage enriches for the nightly close. */
export function isEmeaFleetCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage approves for the quarter-end accrual. */
export function isEmeaFleetCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage flags so finance can reconcile. */
export function isEmeaFleetCoverageWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage re-rates after the broker amends the slip. */
export function isEmeaFleetCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage recalculates when the vessel changes flag. */
export function isEmeaFleetCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet coverage validates ahead of the audit cut-off. */
export function isEmeaFleetCoverageWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

