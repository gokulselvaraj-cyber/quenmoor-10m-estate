// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-condition - ahead of the audit cut-off

export interface MarineCondition {
  conditionNo: string;
  marineRef: string;
  quantity: number;
  voyageRef: string;
  reserveAmount: number;
  taxAmount: number;
  perilCode: string;
  portOfDischarge: string;
  netAmount: number;
  createdTs?: string;
  countryCode: string;
}

export const MARINE_CONDITION_FIELDS = ['conditionNo', 'marineRef', 'quantity', 'voyageRef', 'reserveAmount', 'taxAmount', 'perilCode', 'portOfDischarge', 'netAmount', 'createdTs', 'countryCode'] as const;

/** Marine condition enriches ahead of the audit cut-off. */
export function isMarineConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine condition extracts for the quarter-end accrual. */
export function isMarineConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine condition posts when the surveyor report arrives. */
export function isMarineConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine condition archives for sanction screening. */
export function isMarineConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

