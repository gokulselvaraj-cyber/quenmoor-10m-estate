// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exposure - after the broker amends the slip

export interface ApacCargoExposure {
  exposureNo: string;
  cargoRef: string;
  deductibleAmount: number;
  containerCount: number;
  remarks: string;
  taxAmount: number;
  treatyRef: string;
  netAmount: number;
  brokerRef: string;
}

export const APAC_CARGO_EXPOSURE_FIELDS = ['exposureNo', 'cargoRef', 'deductibleAmount', 'containerCount', 'remarks', 'taxAmount', 'treatyRef', 'netAmount', 'brokerRef'] as const;

/** Apac cargo exposure recalculates so finance can reconcile. */
export function isApacCargoExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure archives for the nightly close. */
export function isApacCargoExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure re-rates ahead of the audit cut-off. */
export function isApacCargoExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure recalculates for the quarter-end accrual. */
export function isApacCargoExposureWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure allocates when the surveyor report arrives. */
export function isApacCargoExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exposure validates for the nightly close. */
export function isApacCargoExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

