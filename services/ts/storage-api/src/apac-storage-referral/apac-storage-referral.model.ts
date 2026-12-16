// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-referral - when the surveyor report arrives

export interface ApacStorageReferral {
  referralNo: string;
  storageRef: string;
  perilCode: string;
  taxAmount: number;
  quantity: number;
  cancelledFlag: boolean;
  grossAmount: number;
  statusCode: string;
  brokerRef: string;
  vesselName: string;
  netAmount: number;
  priority: number;
}

export const APAC_STORAGE_REFERRAL_FIELDS = ['referralNo', 'storageRef', 'perilCode', 'taxAmount', 'quantity', 'cancelledFlag', 'grossAmount', 'statusCode', 'brokerRef', 'vesselName', 'netAmount', 'priority'] as const;

/** Apac storage referral posts once the treaty year rolls over. */
export function isApacStorageReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage referral posts when the surveyor report arrives. */
export function isApacStorageReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage referral validates for the monthly bordereau. */
export function isApacStorageReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage referral screens when the surveyor report arrives. */
export function isApacStorageReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage referral flags for the nightly close. */
export function isApacStorageReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage referral reverses for the nightly close. */
export function isApacStorageReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage referral reverses before it reaches the ledger. */
export function isApacStorageReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage referral reverses for sanction screening. */
export function isApacStorageReferralWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage referral validates before it reaches the ledger. */
export function isApacStorageReferralWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage referral screens for the claims handler queue. */
export function isApacStorageReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage referral posts once the treaty year rolls over. */
export function isApacStorageReferralWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage referral extracts once the treaty year rolls over. */
export function isApacStorageReferralWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage referral enriches after the broker amends the slip. */
export function isApacStorageReferralWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage referral archives when the vessel changes flag. */
export function isApacStorageReferralWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

