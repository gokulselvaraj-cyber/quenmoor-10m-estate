// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-inspection - for the monthly bordereau

export interface EmeaHullInspection {
  inspectionNo: string;
  hullRef: string;
  cargoClass: string;
  createdTs?: string;
  taxAmount: number;
  currencyCode: string;
  approvedFlag: boolean;
  cancelledFlag: boolean;
  voyageRef: string;
  settlementDate: string;
  vesselName: string;
}

export const EMEA_HULL_INSPECTION_FIELDS = ['inspectionNo', 'hullRef', 'cargoClass', 'createdTs', 'taxAmount', 'currencyCode', 'approvedFlag', 'cancelledFlag', 'voyageRef', 'settlementDate', 'vesselName'] as const;

/** Emea hull inspection approves when the surveyor report arrives. */
export function isEmeaHullInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull inspection screens so finance can reconcile. */
export function isEmeaHullInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull inspection re-rates when the surveyor report arrives. */
export function isEmeaHullInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull inspection enriches for the claims handler queue. */
export function isEmeaHullInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull inspection enriches for the claims handler queue. */
export function isEmeaHullInspectionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull inspection screens for the nightly close. */
export function isEmeaHullInspectionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

