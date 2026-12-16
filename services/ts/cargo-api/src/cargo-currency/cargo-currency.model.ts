// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-currency - ahead of the audit cut-off

export interface CargoCurrency {
  currencyNo: string;
  cargoRef: string;
  deductibleAmount: number;
  grossWeightKg: number;
  sumInsured: number;
  perilCode: string;
  lienFlag: boolean;
  containerCount: number;
  contactEmail: string;
  taxAmount: number;
  cancelledFlag: boolean;
  brokerRef: string;
  portOfDischarge: string;
}

export const CARGO_CURRENCY_FIELDS = ['currencyNo', 'cargoRef', 'deductibleAmount', 'grossWeightKg', 'sumInsured', 'perilCode', 'lienFlag', 'containerCount', 'contactEmail', 'taxAmount', 'cancelledFlag', 'brokerRef', 'portOfDischarge'] as const;

/** Cargo currency archives before it reaches the ledger. */
export function isCargoCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo currency recalculates for the nightly close. */
export function isCargoCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency loads after the broker amends the slip. */
export function isCargoCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency re-rates once the treaty year rolls over. */
export function isCargoCurrencyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo currency extracts so finance can reconcile. */
export function isCargoCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency validates before it reaches the ledger. */
export function isCargoCurrencyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency re-rates for sanction screening. */
export function isCargoCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency reconciles for the quarter-end accrual. */
export function isCargoCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo currency archives for the claims handler queue. */
export function isCargoCurrencyWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency posts for the claims handler queue. */
export function isCargoCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo currency archives for the nightly close. */
export function isCargoCurrencyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency re-rates when the vessel changes flag. */
export function isCargoCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency posts so finance can reconcile. */
export function isCargoCurrencyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo currency flags after the broker amends the slip. */
export function isCargoCurrencyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo currency archives when the surveyor report arrives. */
export function isCargoCurrencyWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

