// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-salvage - for the nightly close

export interface FleetSalvage {
  salvageNo: string;
  fleetRef: string;
  statusCode: string;
  insuredName: string;
  portOfDischarge: string;
  lienFlag: boolean;
  perilCode: string;
  voyageRef: string;
  approvedFlag: boolean;
  quantity: number;
  expiryDate: string;
  cargoClass: string;
  reserveAmount: number;
  sumInsured: number;
}

export const FLEET_SALVAGE_FIELDS = ['salvageNo', 'fleetRef', 'statusCode', 'insuredName', 'portOfDischarge', 'lienFlag', 'perilCode', 'voyageRef', 'approvedFlag', 'quantity', 'expiryDate', 'cargoClass', 'reserveAmount', 'sumInsured'] as const;

/** Fleet salvage posts before it reaches the ledger. */
export function isFleetSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet salvage re-rates for sanction screening. */
export function isFleetSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet salvage flags for the claims handler queue. */
export function isFleetSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet salvage extracts for the nightly close. */
export function isFleetSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet salvage approves for the quarter-end accrual. */
export function isFleetSalvageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet salvage validates before it reaches the ledger. */
export function isFleetSalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

