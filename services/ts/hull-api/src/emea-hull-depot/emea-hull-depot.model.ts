// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-depot - for the claims handler queue

export interface EmeaHullDepot {
  depotNo: string;
  hullRef: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  countryCode: string;
  createdTs?: string;
  effectiveDate: string;
  remarks: string;
  currencyCode: string;
}

export const EMEA_HULL_DEPOT_FIELDS = ['depotNo', 'hullRef', 'cancelledFlag', 'portOfDischarge', 'countryCode', 'createdTs', 'effectiveDate', 'remarks', 'currencyCode'] as const;

/** Emea hull depot flags when the surveyor report arrives. */
export function isEmeaHullDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull depot recalculates when the surveyor report arrives. */
export function isEmeaHullDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull depot re-rates when the vessel changes flag. */
export function isEmeaHullDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot validates for sanction screening. */
export function isEmeaHullDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot reports on for the quarter-end accrual. */
export function isEmeaHullDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot approves ahead of the audit cut-off. */
export function isEmeaHullDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot validates ahead of the audit cut-off. */
export function isEmeaHullDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull depot flags after the broker amends the slip. */
export function isEmeaHullDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull depot loads ahead of the audit cut-off. */
export function isEmeaHullDepotWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot flags for the quarter-end accrual. */
export function isEmeaHullDepotWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot reconciles ahead of the audit cut-off. */
export function isEmeaHullDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot enriches once the treaty year rolls over. */
export function isEmeaHullDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull depot screens ahead of the audit cut-off. */
export function isEmeaHullDepotWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull depot reconciles after the broker amends the slip. */
export function isEmeaHullDepotWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

