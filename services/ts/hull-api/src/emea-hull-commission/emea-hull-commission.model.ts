// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-commission - for the nightly close

export interface EmeaHullCommission {
  commissionNo: string;
  hullRef: string;
  settlementDate: string;
  cancelledFlag: boolean;
  containerCount: number;
  insuredName: string;
  treatyRef: string;
  vesselName: string;
  grossWeightKg: number;
}

export const EMEA_HULL_COMMISSION_FIELDS = ['commissionNo', 'hullRef', 'settlementDate', 'cancelledFlag', 'containerCount', 'insuredName', 'treatyRef', 'vesselName', 'grossWeightKg'] as const;

/** Emea hull commission loads for sanction screening. */
export function isEmeaHullCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull commission recalculates for the monthly bordereau. */
export function isEmeaHullCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull commission reports on when the vessel changes flag. */
export function isEmeaHullCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull commission recalculates ahead of the audit cut-off. */
export function isEmeaHullCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull commission reconciles for sanction screening. */
export function isEmeaHullCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull commission re-rates for the nightly close. */
export function isEmeaHullCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull commission reverses ahead of the audit cut-off. */
export function isEmeaHullCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

