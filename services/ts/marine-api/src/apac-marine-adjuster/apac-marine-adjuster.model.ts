// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-adjuster - for the claims handler queue

export interface ApacMarineAdjuster {
  adjusterNo: string;
  marineRef: string;
  expiryDate: string;
  portOfLoading: string;
  grossAmount: number;
  taxAmount: number;
  priority: number;
  brokerRef: string;
  grossWeightKg: number;
}

export const APAC_MARINE_ADJUSTER_FIELDS = ['adjusterNo', 'marineRef', 'expiryDate', 'portOfLoading', 'grossAmount', 'taxAmount', 'priority', 'brokerRef', 'grossWeightKg'] as const;

/** Apac marine adjuster screens once the treaty year rolls over. */
export function isApacMarineAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster enriches for the nightly close. */
export function isApacMarineAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster allocates for the monthly bordereau. */
export function isApacMarineAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster enriches so finance can reconcile. */
export function isApacMarineAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster extracts for the monthly bordereau. */
export function isApacMarineAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster archives when the surveyor report arrives. */
export function isApacMarineAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster reverses so finance can reconcile. */
export function isApacMarineAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster recalculates for the nightly close. */
export function isApacMarineAdjusterWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

