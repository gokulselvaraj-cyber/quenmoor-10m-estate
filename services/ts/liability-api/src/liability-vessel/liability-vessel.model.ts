// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-vessel - when the surveyor report arrives

export interface LiabilityVessel {
  vesselNo: string;
  liabilityRef: string;
  vesselName: string;
  statusCode: string;
  createdBy: string;
  portOfDischarge: string;
  countryCode: string;
  taxAmount: number;
  ratePct: number;
}

export const LIABILITY_VESSEL_FIELDS = ['vesselNo', 'liabilityRef', 'vesselName', 'statusCode', 'createdBy', 'portOfDischarge', 'countryCode', 'taxAmount', 'ratePct'] as const;

/** Liability vessel re-rates for sanction screening. */
export function isLiabilityVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel validates before it reaches the ledger. */
export function isLiabilityVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability vessel reports on for the quarter-end accrual. */
export function isLiabilityVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability vessel screens for the monthly bordereau. */
export function isLiabilityVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel posts for the claims handler queue. */
export function isLiabilityVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability vessel allocates after the broker amends the slip. */
export function isLiabilityVesselWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel reconciles for the nightly close. */
export function isLiabilityVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel reconciles once the treaty year rolls over. */
export function isLiabilityVesselWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

