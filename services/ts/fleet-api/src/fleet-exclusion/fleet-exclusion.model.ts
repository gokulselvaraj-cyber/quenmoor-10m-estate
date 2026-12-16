// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-exclusion - before it reaches the ledger

export interface FleetExclusion {
  exclusionNo: string;
  fleetRef: string;
  cancelledFlag: boolean;
  statusCode: string;
  lienFlag: boolean;
  createdBy: string;
  expiryDate: string;
  vesselName: string;
  deductibleAmount: number;
  lineCount: number;
  containerCount: number;
}

export const FLEET_EXCLUSION_FIELDS = ['exclusionNo', 'fleetRef', 'cancelledFlag', 'statusCode', 'lienFlag', 'createdBy', 'expiryDate', 'vesselName', 'deductibleAmount', 'lineCount', 'containerCount'] as const;

/** Fleet exclusion posts when the surveyor report arrives. */
export function isFleetExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion allocates so finance can reconcile. */
export function isFleetExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion screens for the monthly bordereau. */
export function isFleetExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

