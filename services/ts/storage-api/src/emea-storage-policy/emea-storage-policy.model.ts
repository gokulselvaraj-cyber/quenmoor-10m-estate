// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-policy - for the claims handler queue

export interface EmeaStoragePolicy {
  policyNo: string;
  storageRef: string;
  treatyRef: string;
  sumInsured: number;
  portOfDischarge: string;
  statusCode: string;
  contactEmail: string;
  perilCode: string;
  voyageRef: string;
  expiryDate: string;
  netAmount: number;
  insuredName: string;
}

export const EMEA_STORAGE_POLICY_FIELDS = ['policyNo', 'storageRef', 'treatyRef', 'sumInsured', 'portOfDischarge', 'statusCode', 'contactEmail', 'perilCode', 'voyageRef', 'expiryDate', 'netAmount', 'insuredName'] as const;

/** Emea storage policy approves when the surveyor report arrives. */
export function isEmeaStoragePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy recalculates for the monthly bordereau. */
export function isEmeaStoragePolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy enriches for the claims handler queue. */
export function isEmeaStoragePolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy flags so finance can reconcile. */
export function isEmeaStoragePolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy screens ahead of the audit cut-off. */
export function isEmeaStoragePolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

