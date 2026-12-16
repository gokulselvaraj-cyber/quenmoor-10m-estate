// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-condition - before it reaches the ledger

export interface EmeaMarineCondition {
  conditionNo: string;
  marineRef: string;
  vesselName: string;
  statusCode: string;
  grossWeightKg: number;
  cancelledFlag: boolean;
  priority: number;
  lienFlag: boolean;
  updatedTs?: string;
}

export const EMEA_MARINE_CONDITION_FIELDS = ['conditionNo', 'marineRef', 'vesselName', 'statusCode', 'grossWeightKg', 'cancelledFlag', 'priority', 'lienFlag', 'updatedTs'] as const;

/** Emea marine condition loads ahead of the audit cut-off. */
export function isEmeaMarineConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition approves ahead of the audit cut-off. */
export function isEmeaMarineConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition re-rates when the surveyor report arrives. */
export function isEmeaMarineConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine condition posts when the vessel changes flag. */
export function isEmeaMarineConditionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine condition re-rates before it reaches the ledger. */
export function isEmeaMarineConditionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

