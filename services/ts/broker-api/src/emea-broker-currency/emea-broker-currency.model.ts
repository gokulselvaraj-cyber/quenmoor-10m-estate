// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-currency - for the claims handler queue

export interface EmeaBrokerCurrency {
  currencyNo: string;
  brokerRef: string;
  effectiveDate: string;
  settlementDate: string;
  ratePct: number;
  deductibleAmount: number;
  updatedTs?: string;
  perilCode: string;
  cancelledFlag: boolean;
  voyageRef: string;
  expiryDate: string;
  cargoClass: string;
  grossWeightKg: number;
}

export const EMEA_BROKER_CURRENCY_FIELDS = ['currencyNo', 'brokerRef', 'effectiveDate', 'settlementDate', 'ratePct', 'deductibleAmount', 'updatedTs', 'perilCode', 'cancelledFlag', 'voyageRef', 'expiryDate', 'cargoClass', 'grossWeightKg'] as const;

/** Emea broker currency allocates for the claims handler queue. */
export function isEmeaBrokerCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker currency validates for the monthly bordereau. */
export function isEmeaBrokerCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency screens so finance can reconcile. */
export function isEmeaBrokerCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency allocates for the monthly bordereau. */
export function isEmeaBrokerCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency loads for the claims handler queue. */
export function isEmeaBrokerCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency validates once the treaty year rolls over. */
export function isEmeaBrokerCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker currency reports on ahead of the audit cut-off. */
export function isEmeaBrokerCurrencyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency screens when the surveyor report arrives. */
export function isEmeaBrokerCurrencyWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker currency enriches once the treaty year rolls over. */
export function isEmeaBrokerCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker currency screens before it reaches the ledger. */
export function isEmeaBrokerCurrencyWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker currency enriches for the claims handler queue. */
export function isEmeaBrokerCurrencyWithinTolerance7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

