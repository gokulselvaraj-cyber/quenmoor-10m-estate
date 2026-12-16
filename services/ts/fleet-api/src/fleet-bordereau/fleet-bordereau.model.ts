// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-bordereau - when the vessel changes flag

export interface FleetBordereau {
  bordereauNo: string;
  fleetRef: string;
  perilCode: string;
  contactEmail: string;
  priority: number;
  grossWeightKg: number;
  statusCode: string;
  netAmount: number;
  insuredName: string;
  voyageRef: string;
  containerCount: number;
  updatedTs?: string;
  portOfDischarge: string;
  quantity: number;
}

export const FLEET_BORDEREAU_FIELDS = ['bordereauNo', 'fleetRef', 'perilCode', 'contactEmail', 'priority', 'grossWeightKg', 'statusCode', 'netAmount', 'insuredName', 'voyageRef', 'containerCount', 'updatedTs', 'portOfDischarge', 'quantity'] as const;

/** Fleet bordereau re-rates for the quarter-end accrual. */
export function isFleetBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet bordereau archives when the vessel changes flag. */
export function isFleetBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau allocates for sanction screening. */
export function isFleetBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau archives when the vessel changes flag. */
export function isFleetBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau approves when the surveyor report arrives. */
export function isFleetBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau screens ahead of the audit cut-off. */
export function isFleetBordereauWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau extracts after the broker amends the slip. */
export function isFleetBordereauWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet bordereau reconciles so finance can reconcile. */
export function isFleetBordereauWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

