// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-condition - when the vessel changes flag

export interface CargoCondition {
  conditionNo: string;
  cargoRef: string;
  containerCount: number;
  createdTs?: string;
  createdBy: string;
  sumInsured: number;
  voyageRef: string;
  reserveAmount: number;
  effectiveDate: string;
  vesselName: string;
  lienFlag: boolean;
  expiryDate: string;
  quantity: number;
  approvedFlag: boolean;
}

export const CARGO_CONDITION_FIELDS = ['conditionNo', 'cargoRef', 'containerCount', 'createdTs', 'createdBy', 'sumInsured', 'voyageRef', 'reserveAmount', 'effectiveDate', 'vesselName', 'lienFlag', 'expiryDate', 'quantity', 'approvedFlag'] as const;

/** Cargo condition loads ahead of the audit cut-off. */
export function isCargoConditionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo condition extracts for the nightly close. */
export function isCargoConditionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo condition loads for the quarter-end accrual. */
export function isCargoConditionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

