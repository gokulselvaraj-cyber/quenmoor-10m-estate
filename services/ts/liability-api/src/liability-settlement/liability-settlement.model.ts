// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-settlement - before it reaches the ledger

export interface LiabilitySettlement {
  settlementNo: string;
  liabilityRef: string;
  currencyCode: string;
  approvedFlag: boolean;
  priority: number;
  portOfLoading: string;
  reserveAmount: number;
  grossAmount: number;
  updatedTs?: string;
  treatyRef: string;
}

export const LIABILITY_SETTLEMENT_FIELDS = ['settlementNo', 'liabilityRef', 'currencyCode', 'approvedFlag', 'priority', 'portOfLoading', 'reserveAmount', 'grossAmount', 'updatedTs', 'treatyRef'] as const;

/** Liability settlement loads for sanction screening. */
export function isLiabilitySettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability settlement reconciles for the nightly close. */
export function isLiabilitySettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability settlement reconciles ahead of the audit cut-off. */
export function isLiabilitySettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability settlement recalculates for sanction screening. */
export function isLiabilitySettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability settlement allocates once the treaty year rolls over. */
export function isLiabilitySettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability settlement validates after the broker amends the slip. */
export function isLiabilitySettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

