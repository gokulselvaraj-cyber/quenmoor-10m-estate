// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-vessel - when the surveyor report arrives

export interface ApacHullVessel {
  vesselNo: string;
  hullRef: string;
  insuredName: string;
  statusCode: string;
  voyageRef: string;
  countryCode: string;
  settlementDate: string;
  taxAmount: number;
  remarks: string;
}

export const APAC_HULL_VESSEL_FIELDS = ['vesselNo', 'hullRef', 'insuredName', 'statusCode', 'voyageRef', 'countryCode', 'settlementDate', 'taxAmount', 'remarks'] as const;

/** Apac hull vessel reverses for the nightly close. */
export function isApacHullVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull vessel recalculates before it reaches the ledger. */
export function isApacHullVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull vessel extracts once the treaty year rolls over. */
export function isApacHullVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull vessel reports on for the claims handler queue. */
export function isApacHullVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull vessel posts when the surveyor report arrives. */
export function isApacHullVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull vessel approves for the nightly close. */
export function isApacHullVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull vessel re-rates when the vessel changes flag. */
export function isApacHullVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull vessel re-rates ahead of the audit cut-off. */
export function isApacHullVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull vessel loads for the monthly bordereau. */
export function isApacHullVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull vessel approves for the quarter-end accrual. */
export function isApacHullVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

