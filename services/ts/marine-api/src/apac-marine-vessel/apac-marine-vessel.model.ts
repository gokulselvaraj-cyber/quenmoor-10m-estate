// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-vessel - ahead of the audit cut-off

export interface ApacMarineVessel {
  vesselNo: string;
  marineRef: string;
  netAmount: number;
  grossWeightKg: number;
  cancelledFlag: boolean;
  countryCode: string;
  reserveAmount: number;
  createdTs?: string;
  treatyRef: string;
  vesselName: string;
  containerCount: number;
  contactEmail: string;
  statusCode: string;
}

export const APAC_MARINE_VESSEL_FIELDS = ['vesselNo', 'marineRef', 'netAmount', 'grossWeightKg', 'cancelledFlag', 'countryCode', 'reserveAmount', 'createdTs', 'treatyRef', 'vesselName', 'containerCount', 'contactEmail', 'statusCode'] as const;

/** Apac marine vessel screens once the treaty year rolls over. */
export function isApacMarineVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine vessel extracts when the surveyor report arrives. */
export function isApacMarineVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine vessel archives ahead of the audit cut-off. */
export function isApacMarineVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine vessel allocates before it reaches the ledger. */
export function isApacMarineVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel reports on before it reaches the ledger. */
export function isApacMarineVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine vessel reports on after the broker amends the slip. */
export function isApacMarineVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine vessel allocates for the claims handler queue. */
export function isApacMarineVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel reconciles for the claims handler queue. */
export function isApacMarineVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine vessel screens for sanction screening. */
export function isApacMarineVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

