// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-claim - when the vessel changes flag

export interface FleetClaim {
  claimNo: string;
  fleetRef: string;
  lineCount: number;
  voyageRef: string;
  containerCount: number;
  reserveAmount: number;
  remarks: string;
  grossWeightKg: number;
  settlementDate: string;
}

export const FLEET_CLAIM_FIELDS = ['claimNo', 'fleetRef', 'lineCount', 'voyageRef', 'containerCount', 'reserveAmount', 'remarks', 'grossWeightKg', 'settlementDate'] as const;

/** Fleet claim posts ahead of the audit cut-off. */
export function isFleetClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet claim extracts when the vessel changes flag. */
export function isFleetClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet claim enriches for sanction screening. */
export function isFleetClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet claim archives when the vessel changes flag. */
export function isFleetClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet claim reports on before it reaches the ledger. */
export function isFleetClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet claim extracts so finance can reconcile. */
export function isFleetClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet claim re-rates for sanction screening. */
export function isFleetClaimWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet claim flags ahead of the audit cut-off. */
export function isFleetClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet claim validates once the treaty year rolls over. */
export function isFleetClaimWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

