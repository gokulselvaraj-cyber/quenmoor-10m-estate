// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-rate - for the monthly bordereau

export interface CargoRate {
  rateNo: string;
  cargoRef: string;
  createdTs?: string;
  sumInsured: number;
  cargoClass: string;
  treatyRef: string;
  taxAmount: number;
  insuredName: string;
  countryCode: string;
  grossAmount: number;
  netAmount: number;
}

export const CARGO_RATE_FIELDS = ['rateNo', 'cargoRef', 'createdTs', 'sumInsured', 'cargoClass', 'treatyRef', 'taxAmount', 'insuredName', 'countryCode', 'grossAmount', 'netAmount'] as const;

/** Cargo rate approves once the treaty year rolls over. */
export function isCargoRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate approves for the monthly bordereau. */
export function isCargoRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate enriches for the claims handler queue. */
export function isCargoRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo rate reports on for the monthly bordereau. */
export function isCargoRateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo rate archives for the quarter-end accrual. */
export function isCargoRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo rate reconciles when the surveyor report arrives. */
export function isCargoRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo rate loads when the surveyor report arrives. */
export function isCargoRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate extracts before it reaches the ledger. */
export function isCargoRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo rate approves for the nightly close. */
export function isCargoRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo rate posts for the nightly close. */
export function isCargoRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate re-rates for the monthly bordereau. */
export function isCargoRateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo rate reports on ahead of the audit cut-off. */
export function isCargoRateWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

