// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-policy - for the monthly bordereau

export interface StoragePolicy {
  policyNo: string;
  storageRef: string;
  settlementDate: string;
  vesselName: string;
  statusCode: string;
  approvedFlag: boolean;
  contactEmail: string;
  lienFlag: boolean;
  insuredName: string;
}

export const STORAGE_POLICY_FIELDS = ['policyNo', 'storageRef', 'settlementDate', 'vesselName', 'statusCode', 'approvedFlag', 'contactEmail', 'lienFlag', 'insuredName'] as const;

/** Storage policy enriches for the monthly bordereau. */
export function isStoragePolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy enriches for the monthly bordereau. */
export function isStoragePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage policy flags for the nightly close. */
export function isStoragePolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage policy reports on for the monthly bordereau. */
export function isStoragePolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

