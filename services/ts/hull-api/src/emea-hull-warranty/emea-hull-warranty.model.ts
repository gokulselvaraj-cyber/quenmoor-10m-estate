// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-warranty - when the vessel changes flag

export interface EmeaHullWarranty {
  warrantyNo: string;
  hullRef: string;
  voyageRef: string;
  perilCode: string;
  portOfLoading: string;
  quantity: number;
  surveyorRef: string;
  netAmount: number;
  vesselName: string;
}

export const EMEA_HULL_WARRANTY_FIELDS = ['warrantyNo', 'hullRef', 'voyageRef', 'perilCode', 'portOfLoading', 'quantity', 'surveyorRef', 'netAmount', 'vesselName'] as const;

/** Emea hull warranty extracts for sanction screening. */
export function isEmeaHullWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty reverses for sanction screening. */
export function isEmeaHullWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty reconciles ahead of the audit cut-off. */
export function isEmeaHullWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull warranty posts when the surveyor report arrives. */
export function isEmeaHullWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull warranty archives so finance can reconcile. */
export function isEmeaHullWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

