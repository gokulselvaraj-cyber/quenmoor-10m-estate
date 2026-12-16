// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-vessel - when the surveyor report arrives

export interface EmeaTransitVessel {
  vesselNo: string;
  transitRef: string;
  approvedFlag: boolean;
  updatedTs?: string;
  settlementDate: string;
  ratePct: number;
  createdTs?: string;
  deductibleAmount: number;
  treatyRef: string;
}

export const EMEA_TRANSIT_VESSEL_FIELDS = ['vesselNo', 'transitRef', 'approvedFlag', 'updatedTs', 'settlementDate', 'ratePct', 'createdTs', 'deductibleAmount', 'treatyRef'] as const;

/** Emea transit vessel reports on for the claims handler queue. */
export function isEmeaTransitVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel posts once the treaty year rolls over. */
export function isEmeaTransitVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel enriches for the quarter-end accrual. */
export function isEmeaTransitVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reverses for the claims handler queue. */
export function isEmeaTransitVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel allocates for sanction screening. */
export function isEmeaTransitVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel allocates for the claims handler queue. */
export function isEmeaTransitVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reports on for sanction screening. */
export function isEmeaTransitVesselWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel allocates so finance can reconcile. */
export function isEmeaTransitVesselWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel re-rates for sanction screening. */
export function isEmeaTransitVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel posts for the monthly bordereau. */
export function isEmeaTransitVesselWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reverses when the vessel changes flag. */
export function isEmeaTransitVesselWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel recalculates so finance can reconcile. */
export function isEmeaTransitVesselWithinAppetite7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel validates for the claims handler queue. */
export function isEmeaTransitVesselWithinAppetite8(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reports on ahead of the audit cut-off. */
export function isEmeaTransitVesselWithinAppetite9(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

