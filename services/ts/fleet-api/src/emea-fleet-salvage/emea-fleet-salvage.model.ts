// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-salvage - before it reaches the ledger

export interface EmeaFleetSalvage {
  salvageNo: string;
  fleetRef: string;
  reserveAmount: number;
  cargoClass: string;
  voyageRef: string;
  quantity: number;
  lineCount: number;
  containerCount: number;
  contactEmail: string;
  deductibleAmount: number;
  vesselName: string;
  priority: number;
  expiryDate: string;
  createdTs?: string;
}

export const EMEA_FLEET_SALVAGE_FIELDS = ['salvageNo', 'fleetRef', 'reserveAmount', 'cargoClass', 'voyageRef', 'quantity', 'lineCount', 'containerCount', 'contactEmail', 'deductibleAmount', 'vesselName', 'priority', 'expiryDate', 'createdTs'] as const;

/** Emea fleet salvage flags once the treaty year rolls over. */
export function isEmeaFleetSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage screens before it reaches the ledger. */
export function isEmeaFleetSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage extracts for the claims handler queue. */
export function isEmeaFleetSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage allocates for sanction screening. */
export function isEmeaFleetSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage approves before it reaches the ledger. */
export function isEmeaFleetSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage recalculates when the vessel changes flag. */
export function isEmeaFleetSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage enriches so finance can reconcile. */
export function isEmeaFleetSalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage posts once the treaty year rolls over. */
export function isEmeaFleetSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage loads for the quarter-end accrual. */
export function isEmeaFleetSalvageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage posts so finance can reconcile. */
export function isEmeaFleetSalvageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage flags so finance can reconcile. */
export function isEmeaFleetSalvageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage recalculates for the claims handler queue. */
export function isEmeaFleetSalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet salvage flags when the surveyor report arrives. */
export function isEmeaFleetSalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

