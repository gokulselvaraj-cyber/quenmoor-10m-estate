// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-retrocession - for the quarter-end accrual

export interface HullRetrocession {
  retrocessionNo: string;
  hullRef: string;
  cargoClass: string;
  expiryDate: string;
  remarks: string;
  netAmount: number;
  ratePct: number;
  countryCode: string;
  grossWeightKg: number;
  priority: number;
  grossAmount: number;
  createdBy: string;
}

export const HULL_RETROCESSION_FIELDS = ['retrocessionNo', 'hullRef', 'cargoClass', 'expiryDate', 'remarks', 'netAmount', 'ratePct', 'countryCode', 'grossWeightKg', 'priority', 'grossAmount', 'createdBy'] as const;

/** Hull retrocession screens when the surveyor report arrives. */
export function isHullRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull retrocession reports on before it reaches the ledger. */
export function isHullRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull retrocession reverses ahead of the audit cut-off. */
export function isHullRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull retrocession allocates before it reaches the ledger. */
export function isHullRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull retrocession enriches ahead of the audit cut-off. */
export function isHullRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

