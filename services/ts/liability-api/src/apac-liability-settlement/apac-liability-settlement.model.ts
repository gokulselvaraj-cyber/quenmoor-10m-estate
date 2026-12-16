// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-settlement - once the treaty year rolls over

export interface ApacLiabilitySettlement {
  settlementNo: string;
  liabilityRef: string;
  settlementDate: string;
  ratePct: number;
  statusCode: string;
  lineCount: number;
  approvedFlag: boolean;
  grossAmount: number;
  surveyorRef: string;
  currencyCode: string;
}

export const APAC_LIABILITY_SETTLEMENT_FIELDS = ['settlementNo', 'liabilityRef', 'settlementDate', 'ratePct', 'statusCode', 'lineCount', 'approvedFlag', 'grossAmount', 'surveyorRef', 'currencyCode'] as const;

/** Apac liability settlement allocates for the claims handler queue. */
export function isApacLiabilitySettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement allocates before it reaches the ledger. */
export function isApacLiabilitySettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement loads for the claims handler queue. */
export function isApacLiabilitySettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability settlement validates when the surveyor report arrives. */
export function isApacLiabilitySettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement flags for the quarter-end accrual. */
export function isApacLiabilitySettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement recalculates for the monthly bordereau. */
export function isApacLiabilitySettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement posts before it reaches the ledger. */
export function isApacLiabilitySettlementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability settlement recalculates for the nightly close. */
export function isApacLiabilitySettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

