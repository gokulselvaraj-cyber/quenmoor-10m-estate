// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-excess - for the claims handler queue

export interface HullExcess {
  excessNo: string;
  hullRef: string;
  taxAmount: number;
  cargoClass: string;
  ratePct: number;
  grossWeightKg: number;
  countryCode: string;
  deductibleAmount: number;
  expiryDate: string;
  priority: number;
  updatedTs?: string;
  quantity: number;
}

export const HULL_EXCESS_FIELDS = ['excessNo', 'hullRef', 'taxAmount', 'cargoClass', 'ratePct', 'grossWeightKg', 'countryCode', 'deductibleAmount', 'expiryDate', 'priority', 'updatedTs', 'quantity'] as const;

/** Hull excess loads for the quarter-end accrual. */
export function isHullExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull excess flags for the quarter-end accrual. */
export function isHullExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull excess approves for the quarter-end accrual. */
export function isHullExcessWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull excess extracts when the vessel changes flag. */
export function isHullExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

