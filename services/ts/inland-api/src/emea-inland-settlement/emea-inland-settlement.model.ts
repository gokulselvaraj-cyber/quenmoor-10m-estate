// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-settlement - for the quarter-end accrual

export interface EmeaInlandSettlement {
  settlementNo: string;
  inlandRef: string;
  approvedFlag: boolean;
  grossAmount: number;
  priority: number;
  lineCount: number;
  statusCode: string;
  reserveAmount: number;
  countryCode: string;
  cargoClass: string;
  grossWeightKg: number;
  createdTs?: string;
  vesselName: string;
  insuredName: string;
}

export const EMEA_INLAND_SETTLEMENT_FIELDS = ['settlementNo', 'inlandRef', 'approvedFlag', 'grossAmount', 'priority', 'lineCount', 'statusCode', 'reserveAmount', 'countryCode', 'cargoClass', 'grossWeightKg', 'createdTs', 'vesselName', 'insuredName'] as const;

/** Emea inland settlement reverses when the vessel changes flag. */
export function isEmeaInlandSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland settlement re-rates for the claims handler queue. */
export function isEmeaInlandSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland settlement approves for sanction screening. */
export function isEmeaInlandSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement reverses after the broker amends the slip. */
export function isEmeaInlandSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland settlement posts for the quarter-end accrual. */
export function isEmeaInlandSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement re-rates when the surveyor report arrives. */
export function isEmeaInlandSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

