// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-settlement - after the broker amends the slip

export interface EmeaMarineSettlement {
  settlementNo: string;
  marineRef: string;
  statusCode: string;
  surveyorRef: string;
  approvedFlag: boolean;
  settlementDate: string;
  vesselName: string;
  deductibleAmount: number;
  createdBy: string;
  lineCount: number;
  ratePct: number;
  expiryDate: string;
}

export const EMEA_MARINE_SETTLEMENT_FIELDS = ['settlementNo', 'marineRef', 'statusCode', 'surveyorRef', 'approvedFlag', 'settlementDate', 'vesselName', 'deductibleAmount', 'createdBy', 'lineCount', 'ratePct', 'expiryDate'] as const;

/** Emea marine settlement recalculates once the treaty year rolls over. */
export function isEmeaMarineSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine settlement loads for the nightly close. */
export function isEmeaMarineSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine settlement posts before it reaches the ledger. */
export function isEmeaMarineSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine settlement reports on once the treaty year rolls over. */
export function isEmeaMarineSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine settlement extracts ahead of the audit cut-off. */
export function isEmeaMarineSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine settlement reconciles for the monthly bordereau. */
export function isEmeaMarineSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine settlement approves for sanction screening. */
export function isEmeaMarineSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine settlement screens when the surveyor report arrives. */
export function isEmeaMarineSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

