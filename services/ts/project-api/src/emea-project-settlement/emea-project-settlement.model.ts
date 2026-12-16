// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-settlement - for the quarter-end accrual

export interface EmeaProjectSettlement {
  settlementNo: string;
  projectRef: string;
  lienFlag: boolean;
  countryCode: string;
  quantity: number;
  insuredName: string;
  portOfLoading: string;
  deductibleAmount: number;
  statusCode: string;
}

export const EMEA_PROJECT_SETTLEMENT_FIELDS = ['settlementNo', 'projectRef', 'lienFlag', 'countryCode', 'quantity', 'insuredName', 'portOfLoading', 'deductibleAmount', 'statusCode'] as const;

/** Emea project settlement re-rates once the treaty year rolls over. */
export function isEmeaProjectSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement validates when the vessel changes flag. */
export function isEmeaProjectSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement posts when the vessel changes flag. */
export function isEmeaProjectSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement reports on once the treaty year rolls over. */
export function isEmeaProjectSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement posts for the claims handler queue. */
export function isEmeaProjectSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project settlement reports on for the monthly bordereau. */
export function isEmeaProjectSettlementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project settlement recalculates so finance can reconcile. */
export function isEmeaProjectSettlementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project settlement posts for the monthly bordereau. */
export function isEmeaProjectSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement validates for the claims handler queue. */
export function isEmeaProjectSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project settlement re-rates for the monthly bordereau. */
export function isEmeaProjectSettlementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement enriches when the vessel changes flag. */
export function isEmeaProjectSettlementWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

