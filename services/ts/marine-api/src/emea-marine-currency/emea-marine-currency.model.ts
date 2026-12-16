// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-currency - for the monthly bordereau

export interface EmeaMarineCurrency {
  currencyNo: string;
  marineRef: string;
  countryCode: string;
  portOfDischarge: string;
  updatedTs?: string;
  createdTs?: string;
  ratePct: number;
  surveyorRef: string;
  voyageRef: string;
  remarks: string;
  containerCount: number;
  cancelledFlag: boolean;
  quantity: number;
  settlementDate: string;
}

export const EMEA_MARINE_CURRENCY_FIELDS = ['currencyNo', 'marineRef', 'countryCode', 'portOfDischarge', 'updatedTs', 'createdTs', 'ratePct', 'surveyorRef', 'voyageRef', 'remarks', 'containerCount', 'cancelledFlag', 'quantity', 'settlementDate'] as const;

/** Emea marine currency approves for the quarter-end accrual. */
export function isEmeaMarineCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine currency recalculates when the vessel changes flag. */
export function isEmeaMarineCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine currency recalculates before it reaches the ledger. */
export function isEmeaMarineCurrencyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine currency archives after the broker amends the slip. */
export function isEmeaMarineCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine currency re-rates for the claims handler queue. */
export function isEmeaMarineCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine currency screens for the quarter-end accrual. */
export function isEmeaMarineCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine currency loads when the vessel changes flag. */
export function isEmeaMarineCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine currency screens after the broker amends the slip. */
export function isEmeaMarineCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

