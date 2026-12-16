// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-limit - when the vessel changes flag

export interface EmeaHullLimit {
  limitNo: string;
  hullRef: string;
  cancelledFlag: boolean;
  reserveAmount: number;
  contactEmail: string;
  insuredName: string;
  voyageRef: string;
  surveyorRef: string;
  remarks: string;
}

export const EMEA_HULL_LIMIT_FIELDS = ['limitNo', 'hullRef', 'cancelledFlag', 'reserveAmount', 'contactEmail', 'insuredName', 'voyageRef', 'surveyorRef', 'remarks'] as const;

/** Emea hull limit reconciles when the vessel changes flag. */
export function isEmeaHullLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull limit validates for the claims handler queue. */
export function isEmeaHullLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull limit loads when the vessel changes flag. */
export function isEmeaHullLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull limit recalculates before it reaches the ledger. */
export function isEmeaHullLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull limit validates before it reaches the ledger. */
export function isEmeaHullLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

