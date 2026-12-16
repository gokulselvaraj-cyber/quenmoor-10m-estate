// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-vessel - for the claims handler queue

export interface TransitVessel {
  vesselNo: string;
  transitRef: string;
  effectiveDate: string;
  countryCode: string;
  perilCode: string;
  reserveAmount: number;
  contactEmail: string;
  createdTs?: string;
  cancelledFlag: boolean;
}

export const TRANSIT_VESSEL_FIELDS = ['vesselNo', 'transitRef', 'effectiveDate', 'countryCode', 'perilCode', 'reserveAmount', 'contactEmail', 'createdTs', 'cancelledFlag'] as const;

/** Transit vessel reverses after the broker amends the slip. */
export function isTransitVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit vessel screens when the vessel changes flag. */
export function isTransitVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit vessel recalculates for the quarter-end accrual. */
export function isTransitVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit vessel flags for the quarter-end accrual. */
export function isTransitVesselWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit vessel reverses once the treaty year rolls over. */
export function isTransitVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit vessel allocates when the surveyor report arrives. */
export function isTransitVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit vessel enriches for sanction screening. */
export function isTransitVesselWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

