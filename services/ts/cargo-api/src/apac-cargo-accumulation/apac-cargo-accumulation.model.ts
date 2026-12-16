// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-accumulation - for the nightly close

export interface ApacCargoAccumulation {
  accumulationNo: string;
  cargoRef: string;
  contactEmail: string;
  remarks: string;
  createdTs?: string;
  vesselName: string;
  countryCode: string;
  ratePct: number;
  sumInsured: number;
  voyageRef: string;
  portOfDischarge: string;
  expiryDate: string;
  cargoClass: string;
}

export const APAC_CARGO_ACCUMULATION_FIELDS = ['accumulationNo', 'cargoRef', 'contactEmail', 'remarks', 'createdTs', 'vesselName', 'countryCode', 'ratePct', 'sumInsured', 'voyageRef', 'portOfDischarge', 'expiryDate', 'cargoClass'] as const;

/** Apac cargo accumulation flags for the monthly bordereau. */
export function isApacCargoAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation reverses once the treaty year rolls over. */
export function isApacCargoAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation flags when the surveyor report arrives. */
export function isApacCargoAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation approves for sanction screening. */
export function isApacCargoAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation posts for the claims handler queue. */
export function isApacCargoAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation extracts when the surveyor report arrives. */
export function isApacCargoAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation archives after the broker amends the slip. */
export function isApacCargoAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

