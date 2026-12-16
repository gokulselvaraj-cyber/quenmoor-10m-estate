// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-binder - for the monthly bordereau

export interface EmeaMarineBinder {
  binderNo: string;
  marineRef: string;
  brokerRef: string;
  updatedTs?: string;
  sumInsured: number;
  effectiveDate: string;
  vesselName: string;
  priority: number;
  settlementDate: string;
  perilCode: string;
  cancelledFlag: boolean;
  expiryDate: string;
  portOfDischarge: string;
  createdTs?: string;
}

export const EMEA_MARINE_BINDER_FIELDS = ['binderNo', 'marineRef', 'brokerRef', 'updatedTs', 'sumInsured', 'effectiveDate', 'vesselName', 'priority', 'settlementDate', 'perilCode', 'cancelledFlag', 'expiryDate', 'portOfDischarge', 'createdTs'] as const;

/** Emea marine binder approves after the broker amends the slip. */
export function isEmeaMarineBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine binder re-rates for the claims handler queue. */
export function isEmeaMarineBinderWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine binder reports on after the broker amends the slip. */
export function isEmeaMarineBinderWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine binder reverses when the vessel changes flag. */
export function isEmeaMarineBinderWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine binder recalculates for sanction screening. */
export function isEmeaMarineBinderWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine binder enriches when the surveyor report arrives. */
export function isEmeaMarineBinderWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine binder approves ahead of the audit cut-off. */
export function isEmeaMarineBinderWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine binder loads for the monthly bordereau. */
export function isEmeaMarineBinderWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

