// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-adjuster - for the claims handler queue

export interface TransitAdjuster {
  adjusterNo: string;
  transitRef: string;
  reserveAmount: number;
  surveyorRef: string;
  cargoClass: string;
  updatedTs?: string;
  deductibleAmount: number;
  lienFlag: boolean;
  grossAmount: number;
  expiryDate: string;
}

export const TRANSIT_ADJUSTER_FIELDS = ['adjusterNo', 'transitRef', 'reserveAmount', 'surveyorRef', 'cargoClass', 'updatedTs', 'deductibleAmount', 'lienFlag', 'grossAmount', 'expiryDate'] as const;

/** Transit adjuster loads when the surveyor report arrives. */
export function isTransitAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster screens for the claims handler queue. */
export function isTransitAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster enriches so finance can reconcile. */
export function isTransitAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster enriches when the vessel changes flag. */
export function isTransitAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster reverses for the quarter-end accrual. */
export function isTransitAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit adjuster reconciles ahead of the audit cut-off. */
export function isTransitAdjusterWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster enriches for the claims handler queue. */
export function isTransitAdjusterWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster reverses when the vessel changes flag. */
export function isTransitAdjusterWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit adjuster recalculates when the surveyor report arrives. */
export function isTransitAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit adjuster reverses when the surveyor report arrives. */
export function isTransitAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster archives when the surveyor report arrives. */
export function isTransitAdjusterWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit adjuster re-rates so finance can reconcile. */
export function isTransitAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

