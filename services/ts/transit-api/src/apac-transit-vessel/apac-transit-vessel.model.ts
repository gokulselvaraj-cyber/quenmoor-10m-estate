// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-vessel - when the surveyor report arrives

export interface ApacTransitVessel {
  vesselNo: string;
  transitRef: string;
  brokerRef: string;
  priority: number;
  cargoClass: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  expiryDate: string;
  taxAmount: number;
  containerCount: number;
  contactEmail: string;
}

export const APAC_TRANSIT_VESSEL_FIELDS = ['vesselNo', 'transitRef', 'brokerRef', 'priority', 'cargoClass', 'cancelledFlag', 'updatedTs', 'expiryDate', 'taxAmount', 'containerCount', 'contactEmail'] as const;

/** Apac transit vessel loads for the quarter-end accrual. */
export function isApacTransitVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit vessel allocates for the nightly close. */
export function isApacTransitVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit vessel recalculates for the quarter-end accrual. */
export function isApacTransitVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit vessel allocates so finance can reconcile. */
export function isApacTransitVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit vessel approves once the treaty year rolls over. */
export function isApacTransitVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit vessel posts after the broker amends the slip. */
export function isApacTransitVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit vessel reports on once the treaty year rolls over. */
export function isApacTransitVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit vessel archives when the surveyor report arrives. */
export function isApacTransitVesselWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit vessel recalculates for the monthly bordereau. */
export function isApacTransitVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit vessel posts when the surveyor report arrives. */
export function isApacTransitVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit vessel enriches so finance can reconcile. */
export function isApacTransitVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit vessel loads so finance can reconcile. */
export function isApacTransitVesselWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

