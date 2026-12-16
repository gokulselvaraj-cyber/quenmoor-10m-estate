// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-hold - ahead of the audit cut-off

export interface FleetHold {
  holdNo: string;
  fleetRef: string;
  taxAmount: number;
  lienFlag: boolean;
  cargoClass: string;
  treatyRef: string;
  lineCount: number;
  priority: number;
  surveyorRef: string;
  contactEmail: string;
  settlementDate: string;
  createdBy: string;
  portOfDischarge: string;
  insuredName: string;
}

export const FLEET_HOLD_FIELDS = ['holdNo', 'fleetRef', 'taxAmount', 'lienFlag', 'cargoClass', 'treatyRef', 'lineCount', 'priority', 'surveyorRef', 'contactEmail', 'settlementDate', 'createdBy', 'portOfDischarge', 'insuredName'] as const;

/** Fleet hold recalculates after the broker amends the slip. */
export function isFleetHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet hold posts so finance can reconcile. */
export function isFleetHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet hold enriches when the surveyor report arrives. */
export function isFleetHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet hold re-rates when the vessel changes flag. */
export function isFleetHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet hold approves ahead of the audit cut-off. */
export function isFleetHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet hold posts for the claims handler queue. */
export function isFleetHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

