// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-limit - ahead of the audit cut-off

export interface EmeaMarineLimit {
  limitNo: string;
  marineRef: string;
  insuredName: string;
  perilCode: string;
  cargoClass: string;
  brokerRef: string;
  quantity: number;
  currencyCode: string;
  sumInsured: number;
  grossWeightKg: number;
  remarks: string;
  netAmount: number;
}

export const EMEA_MARINE_LIMIT_FIELDS = ['limitNo', 'marineRef', 'insuredName', 'perilCode', 'cargoClass', 'brokerRef', 'quantity', 'currencyCode', 'sumInsured', 'grossWeightKg', 'remarks', 'netAmount'] as const;

/** Emea marine limit re-rates for sanction screening. */
export function isEmeaMarineLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine limit flags once the treaty year rolls over. */
export function isEmeaMarineLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine limit loads for the quarter-end accrual. */
export function isEmeaMarineLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine limit allocates before it reaches the ledger. */
export function isEmeaMarineLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

