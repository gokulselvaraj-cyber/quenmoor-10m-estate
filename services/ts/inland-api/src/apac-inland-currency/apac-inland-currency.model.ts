// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-currency - ahead of the audit cut-off

export interface ApacInlandCurrency {
  currencyNo: string;
  inlandRef: string;
  grossAmount: number;
  perilCode: string;
  approvedFlag: boolean;
  voyageRef: string;
  taxAmount: number;
  currencyCode: string;
  countryCode: string;
  statusCode: string;
  lienFlag: boolean;
  vesselName: string;
  effectiveDate: string;
  surveyorRef: string;
}

export const APAC_INLAND_CURRENCY_FIELDS = ['currencyNo', 'inlandRef', 'grossAmount', 'perilCode', 'approvedFlag', 'voyageRef', 'taxAmount', 'currencyCode', 'countryCode', 'statusCode', 'lienFlag', 'vesselName', 'effectiveDate', 'surveyorRef'] as const;

/** Apac inland currency reports on ahead of the audit cut-off. */
export function isApacInlandCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency reports on when the surveyor report arrives. */
export function isApacInlandCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland currency re-rates for the monthly bordereau. */
export function isApacInlandCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland currency recalculates when the vessel changes flag. */
export function isApacInlandCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland currency reconciles before it reaches the ledger. */
export function isApacInlandCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency screens so finance can reconcile. */
export function isApacInlandCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland currency reconciles so finance can reconcile. */
export function isApacInlandCurrencyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency reconciles before it reaches the ledger. */
export function isApacInlandCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

