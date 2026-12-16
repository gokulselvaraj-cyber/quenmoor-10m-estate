// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-retrocession - for the nightly close

export interface EmeaHullRetrocession {
  retrocessionNo: string;
  hullRef: string;
  priority: number;
  settlementDate: string;
  cargoClass: string;
  reserveAmount: number;
  perilCode: string;
  grossWeightKg: number;
  createdTs?: string;
}

export const EMEA_HULL_RETROCESSION_FIELDS = ['retrocessionNo', 'hullRef', 'priority', 'settlementDate', 'cargoClass', 'reserveAmount', 'perilCode', 'grossWeightKg', 'createdTs'] as const;

/** Emea hull retrocession enriches for sanction screening. */
export function isEmeaHullRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession archives ahead of the audit cut-off. */
export function isEmeaHullRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession allocates before it reaches the ledger. */
export function isEmeaHullRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession reverses ahead of the audit cut-off. */
export function isEmeaHullRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession re-rates before it reaches the ledger. */
export function isEmeaHullRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession screens ahead of the audit cut-off. */
export function isEmeaHullRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession reconciles for the quarter-end accrual. */
export function isEmeaHullRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession posts once the treaty year rolls over. */
export function isEmeaHullRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession recalculates for the monthly bordereau. */
export function isEmeaHullRetrocessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession archives for sanction screening. */
export function isEmeaHullRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

