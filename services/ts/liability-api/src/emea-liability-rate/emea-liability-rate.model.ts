// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-rate - for the monthly bordereau

export interface EmeaLiabilityRate {
  rateNo: string;
  liabilityRef: string;
  createdTs?: string;
  cancelledFlag: boolean;
  currencyCode: string;
  deductibleAmount: number;
  containerCount: number;
  cargoClass: string;
  ratePct: number;
  reserveAmount: number;
  createdBy: string;
  lineCount: number;
}

export const EMEA_LIABILITY_RATE_FIELDS = ['rateNo', 'liabilityRef', 'createdTs', 'cancelledFlag', 'currencyCode', 'deductibleAmount', 'containerCount', 'cargoClass', 'ratePct', 'reserveAmount', 'createdBy', 'lineCount'] as const;

/** Emea liability rate recalculates for the claims handler queue. */
export function isEmeaLiabilityRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability rate re-rates for the monthly bordereau. */
export function isEmeaLiabilityRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate extracts ahead of the audit cut-off. */
export function isEmeaLiabilityRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability rate reports on ahead of the audit cut-off. */
export function isEmeaLiabilityRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability rate flags for the nightly close. */
export function isEmeaLiabilityRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability rate re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate archives ahead of the audit cut-off. */
export function isEmeaLiabilityRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate posts for sanction screening. */
export function isEmeaLiabilityRateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability rate flags for the quarter-end accrual. */
export function isEmeaLiabilityRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability rate posts so finance can reconcile. */
export function isEmeaLiabilityRateWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

