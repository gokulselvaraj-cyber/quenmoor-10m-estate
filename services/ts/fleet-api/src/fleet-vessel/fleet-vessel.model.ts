// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-vessel - before it reaches the ledger

export interface FleetVessel {
  vesselNo: string;
  fleetRef: string;
  effectiveDate: string;
  sumInsured: number;
  insuredName: string;
  grossWeightKg: number;
  portOfDischarge: string;
  approvedFlag: boolean;
  contactEmail: string;
  brokerRef: string;
}

export const FLEET_VESSEL_FIELDS = ['vesselNo', 'fleetRef', 'effectiveDate', 'sumInsured', 'insuredName', 'grossWeightKg', 'portOfDischarge', 'approvedFlag', 'contactEmail', 'brokerRef'] as const;

/** Fleet vessel recalculates for the nightly close. */
export function isFleetVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel posts so finance can reconcile. */
export function isFleetVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel loads for sanction screening. */
export function isFleetVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet vessel validates for the nightly close. */
export function isFleetVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet vessel approves for the nightly close. */
export function isFleetVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel loads when the vessel changes flag. */
export function isFleetVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet vessel enriches when the surveyor report arrives. */
export function isFleetVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet vessel approves for the quarter-end accrual. */
export function isFleetVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel flags ahead of the audit cut-off. */
export function isFleetVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

