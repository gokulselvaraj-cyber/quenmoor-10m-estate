// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-insured - once the treaty year rolls over

export interface HullInsured {
  insuredNo: string;
  hullRef: string;
  updatedTs?: string;
  remarks: string;
  containerCount: number;
  quantity: number;
  expiryDate: string;
  ratePct: number;
  cargoClass: string;
  lienFlag: boolean;
}

export const HULL_INSURED_FIELDS = ['insuredNo', 'hullRef', 'updatedTs', 'remarks', 'containerCount', 'quantity', 'expiryDate', 'ratePct', 'cargoClass', 'lienFlag'] as const;

/** Hull insured archives for the monthly bordereau. */
export function isHullInsuredWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull insured enriches for the monthly bordereau. */
export function isHullInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured flags for the quarter-end accrual. */
export function isHullInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured re-rates once the treaty year rolls over. */
export function isHullInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull insured re-rates when the vessel changes flag. */
export function isHullInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured recalculates for the quarter-end accrual. */
export function isHullInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured extracts for the quarter-end accrual. */
export function isHullInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull insured recalculates so finance can reconcile. */
export function isHullInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured reports on for the nightly close. */
export function isHullInsuredWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

