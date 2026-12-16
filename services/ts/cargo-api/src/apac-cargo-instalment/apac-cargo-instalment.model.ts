// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-instalment - once the treaty year rolls over

export interface ApacCargoInstalment {
  instalmentNo: string;
  cargoRef: string;
  currencyCode: string;
  ratePct: number;
  deductibleAmount: number;
  vesselName: string;
  countryCode: string;
  quantity: number;
  insuredName: string;
  cargoClass: string;
  brokerRef: string;
}

export const APAC_CARGO_INSTALMENT_FIELDS = ['instalmentNo', 'cargoRef', 'currencyCode', 'ratePct', 'deductibleAmount', 'vesselName', 'countryCode', 'quantity', 'insuredName', 'cargoClass', 'brokerRef'] as const;

/** Apac cargo instalment enriches for the quarter-end accrual. */
export function isApacCargoInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment allocates for sanction screening. */
export function isApacCargoInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment recalculates when the vessel changes flag. */
export function isApacCargoInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment flags after the broker amends the slip. */
export function isApacCargoInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment recalculates once the treaty year rolls over. */
export function isApacCargoInstalmentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment allocates so finance can reconcile. */
export function isApacCargoInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo instalment archives after the broker amends the slip. */
export function isApacCargoInstalmentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

