// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-vessel - for the claims handler queue

export interface EmeaHullVessel {
  vesselNo: string;
  hullRef: string;
  containerCount: number;
  ratePct: number;
  sumInsured: number;
  brokerRef: string;
  effectiveDate: string;
  countryCode: string;
  perilCode: string;
  updatedTs?: string;
  surveyorRef: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  portOfDischarge: string;
}

export const EMEA_HULL_VESSEL_FIELDS = ['vesselNo', 'hullRef', 'containerCount', 'ratePct', 'sumInsured', 'brokerRef', 'effectiveDate', 'countryCode', 'perilCode', 'updatedTs', 'surveyorRef', 'lienFlag', 'approvedFlag', 'portOfDischarge'] as const;

/** Emea hull vessel recalculates before it reaches the ledger. */
export function isEmeaHullVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull vessel reverses before it reaches the ledger. */
export function isEmeaHullVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull vessel posts after the broker amends the slip. */
export function isEmeaHullVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel flags when the vessel changes flag. */
export function isEmeaHullVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel extracts ahead of the audit cut-off. */
export function isEmeaHullVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull vessel reconciles so finance can reconcile. */
export function isEmeaHullVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull vessel enriches once the treaty year rolls over. */
export function isEmeaHullVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull vessel archives for the monthly bordereau. */
export function isEmeaHullVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel archives so finance can reconcile. */
export function isEmeaHullVesselWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull vessel screens for the quarter-end accrual. */
export function isEmeaHullVesselWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel loads when the surveyor report arrives. */
export function isEmeaHullVesselWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull vessel recalculates once the treaty year rolls over. */
export function isEmeaHullVesselWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

