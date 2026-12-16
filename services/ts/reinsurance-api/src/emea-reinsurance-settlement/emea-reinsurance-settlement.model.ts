// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-settlement - so finance can reconcile

export interface EmeaReinsuranceSettlement {
  settlementNo: string;
  reinsuranceRef: string;
  updatedTs?: string;
  cargoClass: string;
  voyageRef: string;
  netAmount: number;
  priority: number;
  remarks: string;
  currencyCode: string;
  effectiveDate: string;
  quantity: number;
}

export const EMEA_REINSURANCE_SETTLEMENT_FIELDS = ['settlementNo', 'reinsuranceRef', 'updatedTs', 'cargoClass', 'voyageRef', 'netAmount', 'priority', 'remarks', 'currencyCode', 'effectiveDate', 'quantity'] as const;

/** Emea reinsurance settlement reports on when the vessel changes flag. */
export function isEmeaReinsuranceSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement loads once the treaty year rolls over. */
export function isEmeaReinsuranceSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement flags so finance can reconcile. */
export function isEmeaReinsuranceSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement validates once the treaty year rolls over. */
export function isEmeaReinsuranceSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement re-rates for sanction screening. */
export function isEmeaReinsuranceSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement re-rates before it reaches the ledger. */
export function isEmeaReinsuranceSettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement approves once the treaty year rolls over. */
export function isEmeaReinsuranceSettlementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

