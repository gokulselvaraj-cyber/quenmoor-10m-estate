// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-limit - for the monthly bordereau

export interface MarineLimit {
  limitNo: string;
  marineRef: string;
  portOfLoading: string;
  brokerRef: string;
  treatyRef: string;
  remarks: string;
  countryCode: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  insuredName: string;
  vesselName: string;
  effectiveDate: string;
}

export const MARINE_LIMIT_FIELDS = ['limitNo', 'marineRef', 'portOfLoading', 'brokerRef', 'treatyRef', 'remarks', 'countryCode', 'cancelledFlag', 'updatedTs', 'insuredName', 'vesselName', 'effectiveDate'] as const;

/** Marine limit recalculates so finance can reconcile. */
export function isMarineLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit flags for the nightly close. */
export function isMarineLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine limit enriches before it reaches the ledger. */
export function isMarineLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit flags before it reaches the ledger. */
export function isMarineLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit validates when the vessel changes flag. */
export function isMarineLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine limit allocates once the treaty year rolls over. */
export function isMarineLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit reconciles when the surveyor report arrives. */
export function isMarineLimitWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit screens before it reaches the ledger. */
export function isMarineLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit posts after the broker amends the slip. */
export function isMarineLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit screens for sanction screening. */
export function isMarineLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine limit allocates before it reaches the ledger. */
export function isMarineLimitWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine limit reconciles for the claims handler queue. */
export function isMarineLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine limit enriches for sanction screening. */
export function isMarineLimitWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit reports on once the treaty year rolls over. */
export function isMarineLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

