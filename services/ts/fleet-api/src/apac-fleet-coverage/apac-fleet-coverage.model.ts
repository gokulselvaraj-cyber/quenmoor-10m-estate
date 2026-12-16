// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-coverage - for the claims handler queue

export interface ApacFleetCoverage {
  coverageNo: string;
  fleetRef: string;
  grossWeightKg: number;
  contactEmail: string;
  statusCode: string;
  taxAmount: number;
  brokerRef: string;
  quantity: number;
  portOfLoading: string;
}

export const APAC_FLEET_COVERAGE_FIELDS = ['coverageNo', 'fleetRef', 'grossWeightKg', 'contactEmail', 'statusCode', 'taxAmount', 'brokerRef', 'quantity', 'portOfLoading'] as const;

/** Apac fleet coverage allocates for the claims handler queue. */
export function isApacFleetCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reverses for the monthly bordereau. */
export function isApacFleetCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reverses for the quarter-end accrual. */
export function isApacFleetCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage recalculates ahead of the audit cut-off. */
export function isApacFleetCoverageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage approves for the nightly close. */
export function isApacFleetCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reverses after the broker amends the slip. */
export function isApacFleetCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reconciles ahead of the audit cut-off. */
export function isApacFleetCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet coverage reverses when the surveyor report arrives. */
export function isApacFleetCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

