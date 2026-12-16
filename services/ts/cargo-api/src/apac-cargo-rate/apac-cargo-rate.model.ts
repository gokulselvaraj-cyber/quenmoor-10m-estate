// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-rate - for the nightly close

export interface ApacCargoRate {
  rateNo: string;
  cargoRef: string;
  updatedTs?: string;
  statusCode: string;
  ratePct: number;
  containerCount: number;
  countryCode: string;
  contactEmail: string;
  quantity: number;
  grossWeightKg: number;
  currencyCode: string;
  portOfLoading: string;
  lienFlag: boolean;
  portOfDischarge: string;
}

export const APAC_CARGO_RATE_FIELDS = ['rateNo', 'cargoRef', 'updatedTs', 'statusCode', 'ratePct', 'containerCount', 'countryCode', 'contactEmail', 'quantity', 'grossWeightKg', 'currencyCode', 'portOfLoading', 'lienFlag', 'portOfDischarge'] as const;

/** Apac cargo rate loads for the nightly close. */
export function isApacCargoRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate approves for the quarter-end accrual. */
export function isApacCargoRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo rate screens once the treaty year rolls over. */
export function isApacCargoRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate reverses before it reaches the ledger. */
export function isApacCargoRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate reports on so finance can reconcile. */
export function isApacCargoRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate reverses for the quarter-end accrual. */
export function isApacCargoRateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo rate archives ahead of the audit cut-off. */
export function isApacCargoRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo rate recalculates for sanction screening. */
export function isApacCargoRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate loads for the nightly close. */
export function isApacCargoRateWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo rate archives once the treaty year rolls over. */
export function isApacCargoRateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

