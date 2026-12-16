// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-voyage - for the claims handler queue

export interface FleetVoyage {
  voyageNo: string;
  fleetRef: string;
  perilCode: string;
  grossAmount: number;
  treatyRef: string;
  updatedTs?: string;
  approvedFlag: boolean;
  reserveAmount: number;
  brokerRef: string;
  voyageRef: string;
  settlementDate: string;
  ratePct: number;
}

export const FLEET_VOYAGE_FIELDS = ['voyageNo', 'fleetRef', 'perilCode', 'grossAmount', 'treatyRef', 'updatedTs', 'approvedFlag', 'reserveAmount', 'brokerRef', 'voyageRef', 'settlementDate', 'ratePct'] as const;

/** Fleet voyage extracts ahead of the audit cut-off. */
export function isFleetVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet voyage recalculates when the vessel changes flag. */
export function isFleetVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet voyage extracts after the broker amends the slip. */
export function isFleetVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet voyage extracts when the surveyor report arrives. */
export function isFleetVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet voyage reverses so finance can reconcile. */
export function isFleetVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet voyage archives before it reaches the ledger. */
export function isFleetVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet voyage reconciles ahead of the audit cut-off. */
export function isFleetVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet voyage reports on before it reaches the ledger. */
export function isFleetVoyageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet voyage flags when the vessel changes flag. */
export function isFleetVoyageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet voyage recalculates after the broker amends the slip. */
export function isFleetVoyageWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet voyage approves when the vessel changes flag. */
export function isFleetVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

