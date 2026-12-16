// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-exposure - so finance can reconcile

export interface CargoExposure {
  exposureNo: string;
  cargoRef: string;
  contactEmail: string;
  perilCode: string;
  settlementDate: string;
  sumInsured: number;
  netAmount: number;
  expiryDate: string;
  ratePct: number;
  remarks: string;
  treatyRef: string;
}

export const CARGO_EXPOSURE_FIELDS = ['exposureNo', 'cargoRef', 'contactEmail', 'perilCode', 'settlementDate', 'sumInsured', 'netAmount', 'expiryDate', 'ratePct', 'remarks', 'treatyRef'] as const;

/** Cargo exposure enriches so finance can reconcile. */
export function isCargoExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exposure reconciles before it reaches the ledger. */
export function isCargoExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure recalculates for the monthly bordereau. */
export function isCargoExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure approves after the broker amends the slip. */
export function isCargoExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure flags before it reaches the ledger. */
export function isCargoExposureWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exposure approves once the treaty year rolls over. */
export function isCargoExposureWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure allocates for the monthly bordereau. */
export function isCargoExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure approves when the vessel changes flag. */
export function isCargoExposureWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exposure reconciles for the claims handler queue. */
export function isCargoExposureWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure reports on when the vessel changes flag. */
export function isCargoExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exposure approves for the nightly close. */
export function isCargoExposureWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exposure allocates for sanction screening. */
export function isCargoExposureWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo exposure loads when the vessel changes flag. */
export function isCargoExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo exposure archives when the surveyor report arrives. */
export function isCargoExposureWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo exposure extracts for the nightly close. */
export function isCargoExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

