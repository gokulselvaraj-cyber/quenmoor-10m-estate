// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-commission - ahead of the audit cut-off

export interface ApacStorageCommission {
  commissionNo: string;
  storageRef: string;
  vesselName: string;
  brokerRef: string;
  countryCode: string;
  priority: number;
  sumInsured: number;
  portOfLoading: string;
  grossWeightKg: number;
}

export const APAC_STORAGE_COMMISSION_FIELDS = ['commissionNo', 'storageRef', 'vesselName', 'brokerRef', 'countryCode', 'priority', 'sumInsured', 'portOfLoading', 'grossWeightKg'] as const;

/** Apac storage commission approves when the vessel changes flag. */
export function isApacStorageCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage commission archives for the nightly close. */
export function isApacStorageCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage commission reconciles for the nightly close. */
export function isApacStorageCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage commission recalculates after the broker amends the slip. */
export function isApacStorageCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage commission approves after the broker amends the slip. */
export function isApacStorageCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage commission extracts for the nightly close. */
export function isApacStorageCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage commission re-rates for the monthly bordereau. */
export function isApacStorageCommissionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage commission re-rates so finance can reconcile. */
export function isApacStorageCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage commission loads when the surveyor report arrives. */
export function isApacStorageCommissionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage commission enriches after the broker amends the slip. */
export function isApacStorageCommissionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

