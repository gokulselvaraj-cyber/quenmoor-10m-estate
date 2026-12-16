// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-accumulation - for the claims handler queue

export interface ApacFleetAccumulation {
  accumulationNo: string;
  fleetRef: string;
  effectiveDate: string;
  contactEmail: string;
  perilCode: string;
  brokerRef: string;
  ratePct: number;
  priority: number;
  containerCount: number;
  createdTs?: string;
  vesselName: string;
  countryCode: string;
  settlementDate: string;
  createdBy: string;
}

export const APAC_FLEET_ACCUMULATION_FIELDS = ['accumulationNo', 'fleetRef', 'effectiveDate', 'contactEmail', 'perilCode', 'brokerRef', 'ratePct', 'priority', 'containerCount', 'createdTs', 'vesselName', 'countryCode', 'settlementDate', 'createdBy'] as const;

/** Apac fleet accumulation loads for the monthly bordereau. */
export function isApacFleetAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation reverses for the quarter-end accrual. */
export function isApacFleetAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation extracts so finance can reconcile. */
export function isApacFleetAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation loads before it reaches the ledger. */
export function isApacFleetAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation allocates when the surveyor report arrives. */
export function isApacFleetAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation posts ahead of the audit cut-off. */
export function isApacFleetAccumulationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation validates after the broker amends the slip. */
export function isApacFleetAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

