// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-settlement - once the treaty year rolls over

export interface EmeaHullSettlement {
  settlementNo: string;
  hullRef: string;
  settlementDate: string;
  surveyorRef: string;
  currencyCode: string;
  contactEmail: string;
  deductibleAmount: number;
  priority: number;
  voyageRef: string;
  statusCode: string;
}

export const EMEA_HULL_SETTLEMENT_FIELDS = ['settlementNo', 'hullRef', 'settlementDate', 'surveyorRef', 'currencyCode', 'contactEmail', 'deductibleAmount', 'priority', 'voyageRef', 'statusCode'] as const;

/** Emea hull settlement recalculates for sanction screening. */
export function isEmeaHullSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull settlement archives before it reaches the ledger. */
export function isEmeaHullSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull settlement approves so finance can reconcile. */
export function isEmeaHullSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull settlement reconciles for the monthly bordereau. */
export function isEmeaHullSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull settlement recalculates for sanction screening. */
export function isEmeaHullSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

