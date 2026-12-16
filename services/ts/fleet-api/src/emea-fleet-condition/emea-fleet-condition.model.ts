// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-condition - before it reaches the ledger

export interface EmeaFleetCondition {
  conditionNo: string;
  fleetRef: string;
  grossAmount: number;
  remarks: string;
  deductibleAmount: number;
  effectiveDate: string;
  taxAmount: number;
  settlementDate: string;
  expiryDate: string;
  lienFlag: boolean;
  grossWeightKg: number;
}

export const EMEA_FLEET_CONDITION_FIELDS = ['conditionNo', 'fleetRef', 'grossAmount', 'remarks', 'deductibleAmount', 'effectiveDate', 'taxAmount', 'settlementDate', 'expiryDate', 'lienFlag', 'grossWeightKg'] as const;

/** Emea fleet condition re-rates when the surveyor report arrives. */
export function isEmeaFleetConditionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition loads for the quarter-end accrual. */
export function isEmeaFleetConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition loads when the vessel changes flag. */
export function isEmeaFleetConditionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet condition extracts for the monthly bordereau. */
export function isEmeaFleetConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition reverses for the quarter-end accrual. */
export function isEmeaFleetConditionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet condition reports on for the nightly close. */
export function isEmeaFleetConditionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

