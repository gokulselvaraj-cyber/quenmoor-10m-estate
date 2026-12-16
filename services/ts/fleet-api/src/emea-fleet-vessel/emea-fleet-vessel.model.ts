// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-vessel - for the nightly close

export interface EmeaFleetVessel {
  vesselNo: string;
  fleetRef: string;
  insuredName: string;
  quantity: number;
  ratePct: number;
  lienFlag: boolean;
  contactEmail: string;
  portOfDischarge: string;
  taxAmount: number;
  priority: number;
}

export const EMEA_FLEET_VESSEL_FIELDS = ['vesselNo', 'fleetRef', 'insuredName', 'quantity', 'ratePct', 'lienFlag', 'contactEmail', 'portOfDischarge', 'taxAmount', 'priority'] as const;

/** Emea fleet vessel approves for the claims handler queue. */
export function isEmeaFleetVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel reports on for sanction screening. */
export function isEmeaFleetVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel reports on when the surveyor report arrives. */
export function isEmeaFleetVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel approves ahead of the audit cut-off. */
export function isEmeaFleetVesselWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel posts once the treaty year rolls over. */
export function isEmeaFleetVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel re-rates before it reaches the ledger. */
export function isEmeaFleetVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel allocates for the claims handler queue. */
export function isEmeaFleetVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel archives after the broker amends the slip. */
export function isEmeaFleetVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel enriches so finance can reconcile. */
export function isEmeaFleetVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel validates for the nightly close. */
export function isEmeaFleetVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel loads for sanction screening. */
export function isEmeaFleetVesselWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel validates for the nightly close. */
export function isEmeaFleetVesselWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel enriches for the nightly close. */
export function isEmeaFleetVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel flags before it reaches the ledger. */
export function isEmeaFleetVesselWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

