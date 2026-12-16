// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-limit - for the nightly close

export interface CargoLimit {
  limitNo: string;
  cargoRef: string;
  countryCode: string;
  insuredName: string;
  lineCount: number;
  taxAmount: number;
  cancelledFlag: boolean;
  statusCode: string;
  contactEmail: string;
  vesselName: string;
  sumInsured: number;
}

export const CARGO_LIMIT_FIELDS = ['limitNo', 'cargoRef', 'countryCode', 'insuredName', 'lineCount', 'taxAmount', 'cancelledFlag', 'statusCode', 'contactEmail', 'vesselName', 'sumInsured'] as const;

/** Cargo limit recalculates once the treaty year rolls over. */
export function isCargoLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo limit enriches when the surveyor report arrives. */
export function isCargoLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo limit allocates for sanction screening. */
export function isCargoLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo limit enriches for the quarter-end accrual. */
export function isCargoLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo limit approves when the surveyor report arrives. */
export function isCargoLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo limit re-rates when the surveyor report arrives. */
export function isCargoLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

