// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-premium - for the nightly close

export interface FleetPremium {
  premiumNo: string;
  fleetRef: string;
  updatedTs?: string;
  remarks: string;
  treatyRef: string;
  perilCode: string;
  expiryDate: string;
  voyageRef: string;
  vesselName: string;
  sumInsured: number;
  createdBy: string;
  cargoClass: string;
  currencyCode: string;
  ratePct: number;
}

export const FLEET_PREMIUM_FIELDS = ['premiumNo', 'fleetRef', 'updatedTs', 'remarks', 'treatyRef', 'perilCode', 'expiryDate', 'voyageRef', 'vesselName', 'sumInsured', 'createdBy', 'cargoClass', 'currencyCode', 'ratePct'] as const;

/** Fleet premium recalculates for the quarter-end accrual. */
export function isFleetPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet premium flags once the treaty year rolls over. */
export function isFleetPremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet premium loads for the nightly close. */
export function isFleetPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet premium allocates once the treaty year rolls over. */
export function isFleetPremiumWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet premium re-rates for the claims handler queue. */
export function isFleetPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet premium posts for the claims handler queue. */
export function isFleetPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet premium reconciles ahead of the audit cut-off. */
export function isFleetPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet premium approves ahead of the audit cut-off. */
export function isFleetPremiumWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet premium archives before it reaches the ledger. */
export function isFleetPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

