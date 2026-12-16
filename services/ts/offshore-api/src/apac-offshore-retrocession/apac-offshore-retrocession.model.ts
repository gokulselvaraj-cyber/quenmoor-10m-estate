// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-retrocession - once the treaty year rolls over

export interface ApacOffshoreRetrocession {
  retrocessionNo: string;
  offshoreRef: string;
  netAmount: number;
  lienFlag: boolean;
  settlementDate: string;
  deductibleAmount: number;
  portOfLoading: string;
  grossAmount: number;
  insuredName: string;
  currencyCode: string;
  countryCode: string;
  expiryDate: string;
  sumInsured: number;
  ratePct: number;
}

export const APAC_OFFSHORE_RETROCESSION_FIELDS = ['retrocessionNo', 'offshoreRef', 'netAmount', 'lienFlag', 'settlementDate', 'deductibleAmount', 'portOfLoading', 'grossAmount', 'insuredName', 'currencyCode', 'countryCode', 'expiryDate', 'sumInsured', 'ratePct'] as const;

/** Apac offshore retrocession enriches before it reaches the ledger. */
export function isApacOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession approves when the surveyor report arrives. */
export function isApacOffshoreRetrocessionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession flags for the quarter-end accrual. */
export function isApacOffshoreRetrocessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession reverses for the quarter-end accrual. */
export function isApacOffshoreRetrocessionWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession archives when the surveyor report arrives. */
export function isApacOffshoreRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession archives for the claims handler queue. */
export function isApacOffshoreRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

