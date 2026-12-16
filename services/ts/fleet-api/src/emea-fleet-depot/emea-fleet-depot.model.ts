// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-depot - ahead of the audit cut-off

export interface EmeaFleetDepot {
  depotNo: string;
  fleetRef: string;
  statusCode: string;
  voyageRef: string;
  quantity: number;
  grossWeightKg: number;
  expiryDate: string;
  brokerRef: string;
  vesselName: string;
  contactEmail: string;
  grossAmount: number;
  insuredName: string;
  containerCount: number;
}

export const EMEA_FLEET_DEPOT_FIELDS = ['depotNo', 'fleetRef', 'statusCode', 'voyageRef', 'quantity', 'grossWeightKg', 'expiryDate', 'brokerRef', 'vesselName', 'contactEmail', 'grossAmount', 'insuredName', 'containerCount'] as const;

/** Emea fleet depot approves for the claims handler queue. */
export function isEmeaFleetDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet depot approves so finance can reconcile. */
export function isEmeaFleetDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet depot approves for the monthly bordereau. */
export function isEmeaFleetDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet depot allocates for sanction screening. */
export function isEmeaFleetDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet depot reverses before it reaches the ledger. */
export function isEmeaFleetDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet depot screens when the vessel changes flag. */
export function isEmeaFleetDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet depot reverses for the claims handler queue. */
export function isEmeaFleetDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet depot re-rates once the treaty year rolls over. */
export function isEmeaFleetDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet depot enriches for the monthly bordereau. */
export function isEmeaFleetDepotWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet depot recalculates after the broker amends the slip. */
export function isEmeaFleetDepotWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet depot approves ahead of the audit cut-off. */
export function isEmeaFleetDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet depot reconciles after the broker amends the slip. */
export function isEmeaFleetDepotWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet depot approves when the vessel changes flag. */
export function isEmeaFleetDepotWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet depot extracts ahead of the audit cut-off. */
export function isEmeaFleetDepotWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet depot reverses before it reaches the ledger. */
export function isEmeaFleetDepotWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

