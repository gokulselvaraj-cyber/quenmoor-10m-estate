// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-inspection - for the nightly close

export interface FleetInspection {
  inspectionNo: string;
  fleetRef: string;
  containerCount: number;
  ratePct: number;
  voyageRef: string;
  netAmount: number;
  portOfLoading: string;
  contactEmail: string;
  sumInsured: number;
  grossWeightKg: number;
  grossAmount: number;
  perilCode: string;
  statusCode: string;
  reserveAmount: number;
}

export const FLEET_INSPECTION_FIELDS = ['inspectionNo', 'fleetRef', 'containerCount', 'ratePct', 'voyageRef', 'netAmount', 'portOfLoading', 'contactEmail', 'sumInsured', 'grossWeightKg', 'grossAmount', 'perilCode', 'statusCode', 'reserveAmount'] as const;

/** Fleet inspection extracts ahead of the audit cut-off. */
export function isFleetInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection re-rates once the treaty year rolls over. */
export function isFleetInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection reverses for sanction screening. */
export function isFleetInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection re-rates for the monthly bordereau. */
export function isFleetInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet inspection loads for sanction screening. */
export function isFleetInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection screens when the vessel changes flag. */
export function isFleetInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection recalculates so finance can reconcile. */
export function isFleetInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection extracts when the surveyor report arrives. */
export function isFleetInspectionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection extracts before it reaches the ledger. */
export function isFleetInspectionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection allocates for sanction screening. */
export function isFleetInspectionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet inspection flags for sanction screening. */
export function isFleetInspectionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet inspection reports on for the monthly bordereau. */
export function isFleetInspectionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection enriches after the broker amends the slip. */
export function isFleetInspectionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection enriches for the claims handler queue. */
export function isFleetInspectionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet inspection recalculates when the surveyor report arrives. */
export function isFleetInspectionWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

