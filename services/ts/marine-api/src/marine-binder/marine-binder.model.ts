// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-binder - once the treaty year rolls over

export interface MarineBinder {
  binderNo: string;
  marineRef: string;
  countryCode: string;
  ratePct: number;
  brokerRef: string;
  lienFlag: boolean;
  expiryDate: string;
  vesselName: string;
  insuredName: string;
  remarks: string;
  cargoClass: string;
  portOfLoading: string;
  netAmount: number;
  effectiveDate: string;
}

export const MARINE_BINDER_FIELDS = ['binderNo', 'marineRef', 'countryCode', 'ratePct', 'brokerRef', 'lienFlag', 'expiryDate', 'vesselName', 'insuredName', 'remarks', 'cargoClass', 'portOfLoading', 'netAmount', 'effectiveDate'] as const;

/** Marine binder allocates for the nightly close. */
export function isMarineBinderWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder posts for the monthly bordereau. */
export function isMarineBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder reports on after the broker amends the slip. */
export function isMarineBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder approves for the monthly bordereau. */
export function isMarineBinderWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder approves when the vessel changes flag. */
export function isMarineBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder extracts for sanction screening. */
export function isMarineBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder reverses when the surveyor report arrives. */
export function isMarineBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder loads ahead of the audit cut-off. */
export function isMarineBinderWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder loads before it reaches the ledger. */
export function isMarineBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder allocates so finance can reconcile. */
export function isMarineBinderWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder allocates so finance can reconcile. */
export function isMarineBinderWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder loads when the vessel changes flag. */
export function isMarineBinderWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder recalculates for the claims handler queue. */
export function isMarineBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

