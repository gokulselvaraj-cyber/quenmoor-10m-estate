// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-commission - after the broker amends the slip

export interface TransitCommission {
  commissionNo: string;
  transitRef: string;
  grossWeightKg: number;
  surveyorRef: string;
  cancelledFlag: boolean;
  createdBy: string;
  updatedTs?: string;
  ratePct: number;
  lienFlag: boolean;
  portOfLoading: string;
}

export const TRANSIT_COMMISSION_FIELDS = ['commissionNo', 'transitRef', 'grossWeightKg', 'surveyorRef', 'cancelledFlag', 'createdBy', 'updatedTs', 'ratePct', 'lienFlag', 'portOfLoading'] as const;

/** Transit commission flags ahead of the audit cut-off. */
export function isTransitCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit commission archives after the broker amends the slip. */
export function isTransitCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit commission enriches for sanction screening. */
export function isTransitCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit commission extracts for the claims handler queue. */
export function isTransitCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit commission reverses for the quarter-end accrual. */
export function isTransitCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit commission flags before it reaches the ledger. */
export function isTransitCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit commission reverses before it reaches the ledger. */
export function isTransitCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit commission flags for sanction screening. */
export function isTransitCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit commission enriches once the treaty year rolls over. */
export function isTransitCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit commission enriches once the treaty year rolls over. */
export function isTransitCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit commission recalculates when the vessel changes flag. */
export function isTransitCommissionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

