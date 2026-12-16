// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-claim - when the surveyor report arrives

export interface ApacFleetClaim {
  claimNo: string;
  fleetRef: string;
  voyageRef: string;
  statusCode: string;
  approvedFlag: boolean;
  quantity: number;
  createdBy: string;
  perilCode: string;
  priority: number;
  lineCount: number;
  vesselName: string;
  brokerRef: string;
  cancelledFlag: boolean;
  ratePct: number;
}

export const APAC_FLEET_CLAIM_FIELDS = ['claimNo', 'fleetRef', 'voyageRef', 'statusCode', 'approvedFlag', 'quantity', 'createdBy', 'perilCode', 'priority', 'lineCount', 'vesselName', 'brokerRef', 'cancelledFlag', 'ratePct'] as const;

/** Apac fleet claim validates so finance can reconcile. */
export function isApacFleetClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet claim approves before it reaches the ledger. */
export function isApacFleetClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim validates for sanction screening. */
export function isApacFleetClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim validates for the quarter-end accrual. */
export function isApacFleetClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim screens so finance can reconcile. */
export function isApacFleetClaimWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim loads so finance can reconcile. */
export function isApacFleetClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim allocates for the quarter-end accrual. */
export function isApacFleetClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim flags for sanction screening. */
export function isApacFleetClaimWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim reconciles for the claims handler queue. */
export function isApacFleetClaimWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim approves after the broker amends the slip. */
export function isApacFleetClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim reconciles for sanction screening. */
export function isApacFleetClaimWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

