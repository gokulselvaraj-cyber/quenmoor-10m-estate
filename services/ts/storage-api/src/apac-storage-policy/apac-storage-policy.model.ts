// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-policy - after the broker amends the slip

export interface ApacStoragePolicy {
  policyNo: string;
  storageRef: string;
  portOfLoading: string;
  priority: number;
  voyageRef: string;
  deductibleAmount: number;
  brokerRef: string;
  lineCount: number;
  effectiveDate: string;
  quantity: number;
  taxAmount: number;
  grossAmount: number;
  vesselName: string;
  reserveAmount: number;
}

export const APAC_STORAGE_POLICY_FIELDS = ['policyNo', 'storageRef', 'portOfLoading', 'priority', 'voyageRef', 'deductibleAmount', 'brokerRef', 'lineCount', 'effectiveDate', 'quantity', 'taxAmount', 'grossAmount', 'vesselName', 'reserveAmount'] as const;

/** Apac storage policy reconciles for the quarter-end accrual. */
export function isApacStoragePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy reverses for the claims handler queue. */
export function isApacStoragePolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy posts for the claims handler queue. */
export function isApacStoragePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy reverses before it reaches the ledger. */
export function isApacStoragePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy enriches once the treaty year rolls over. */
export function isApacStoragePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy reverses when the vessel changes flag. */
export function isApacStoragePolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage policy archives before it reaches the ledger. */
export function isApacStoragePolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage policy posts when the surveyor report arrives. */
export function isApacStoragePolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy allocates for the claims handler queue. */
export function isApacStoragePolicyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage policy validates when the surveyor report arrives. */
export function isApacStoragePolicyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

