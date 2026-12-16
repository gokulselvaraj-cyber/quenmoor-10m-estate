// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-vessel - when the surveyor report arrives

export interface HullVessel {
  vesselNo: string;
  hullRef: string;
  ratePct: number;
  grossWeightKg: number;
  createdBy: string;
  cancelledFlag: boolean;
  containerCount: number;
  lienFlag: boolean;
  brokerRef: string;
  voyageRef: string;
}

export const HULL_VESSEL_FIELDS = ['vesselNo', 'hullRef', 'ratePct', 'grossWeightKg', 'createdBy', 'cancelledFlag', 'containerCount', 'lienFlag', 'brokerRef', 'voyageRef'] as const;

/** Hull vessel archives before it reaches the ledger. */
export function isHullVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull vessel posts for the monthly bordereau. */
export function isHullVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull vessel validates for the nightly close. */
export function isHullVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull vessel flags for the quarter-end accrual. */
export function isHullVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull vessel approves so finance can reconcile. */
export function isHullVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

