// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-rate - so finance can reconcile

export interface EmeaTransitRate {
  rateNo: string;
  transitRef: string;
  cancelledFlag: boolean;
  grossWeightKg: number;
  ratePct: number;
  createdTs?: string;
  voyageRef: string;
  perilCode: string;
  deductibleAmount: number;
  effectiveDate: string;
  settlementDate: string;
}

export const EMEA_TRANSIT_RATE_FIELDS = ['rateNo', 'transitRef', 'cancelledFlag', 'grossWeightKg', 'ratePct', 'createdTs', 'voyageRef', 'perilCode', 'deductibleAmount', 'effectiveDate', 'settlementDate'] as const;

/** Emea transit rate reconciles for the quarter-end accrual. */
export function isEmeaTransitRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate reconciles after the broker amends the slip. */
export function isEmeaTransitRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate reports on so finance can reconcile. */
export function isEmeaTransitRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit rate reports on for sanction screening. */
export function isEmeaTransitRateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate extracts so finance can reconcile. */
export function isEmeaTransitRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate extracts when the vessel changes flag. */
export function isEmeaTransitRateWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit rate validates before it reaches the ledger. */
export function isEmeaTransitRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate recalculates when the vessel changes flag. */
export function isEmeaTransitRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit rate enriches before it reaches the ledger. */
export function isEmeaTransitRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate posts ahead of the audit cut-off. */
export function isEmeaTransitRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

