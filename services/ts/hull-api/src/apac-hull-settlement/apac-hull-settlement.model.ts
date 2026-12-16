// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-settlement - before it reaches the ledger

export interface ApacHullSettlement {
  settlementNo: string;
  hullRef: string;
  treatyRef: string;
  reserveAmount: number;
  surveyorRef: string;
  countryCode: string;
  settlementDate: string;
  grossAmount: number;
  expiryDate: string;
  portOfDischarge: string;
  statusCode: string;
  priority: number;
  remarks: string;
  currencyCode: string;
}

export const APAC_HULL_SETTLEMENT_FIELDS = ['settlementNo', 'hullRef', 'treatyRef', 'reserveAmount', 'surveyorRef', 'countryCode', 'settlementDate', 'grossAmount', 'expiryDate', 'portOfDischarge', 'statusCode', 'priority', 'remarks', 'currencyCode'] as const;

/** Apac hull settlement re-rates after the broker amends the slip. */
export function isApacHullSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull settlement validates when the vessel changes flag. */
export function isApacHullSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull settlement re-rates for the nightly close. */
export function isApacHullSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull settlement enriches for the nightly close. */
export function isApacHullSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull settlement recalculates after the broker amends the slip. */
export function isApacHullSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

