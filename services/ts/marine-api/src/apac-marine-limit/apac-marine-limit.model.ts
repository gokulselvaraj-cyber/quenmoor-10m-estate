// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-limit - for sanction screening

export interface ApacMarineLimit {
  limitNo: string;
  marineRef: string;
  expiryDate: string;
  taxAmount: number;
  createdBy: string;
  createdTs?: string;
  lienFlag: boolean;
  portOfDischarge: string;
  updatedTs?: string;
  priority: number;
}

export const APAC_MARINE_LIMIT_FIELDS = ['limitNo', 'marineRef', 'expiryDate', 'taxAmount', 'createdBy', 'createdTs', 'lienFlag', 'portOfDischarge', 'updatedTs', 'priority'] as const;

/** Apac marine limit reports on when the surveyor report arrives. */
export function isApacMarineLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine limit allocates when the surveyor report arrives. */
export function isApacMarineLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit reports on after the broker amends the slip. */
export function isApacMarineLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit recalculates ahead of the audit cut-off. */
export function isApacMarineLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit screens after the broker amends the slip. */
export function isApacMarineLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit loads for the nightly close. */
export function isApacMarineLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine limit loads once the treaty year rolls over. */
export function isApacMarineLimitWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine limit reports on when the surveyor report arrives. */
export function isApacMarineLimitWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

