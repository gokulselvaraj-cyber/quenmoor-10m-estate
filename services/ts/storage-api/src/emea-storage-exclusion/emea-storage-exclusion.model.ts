// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-exclusion - for the nightly close

export interface EmeaStorageExclusion {
  exclusionNo: string;
  storageRef: string;
  brokerRef: string;
  containerCount: number;
  surveyorRef: string;
  deductibleAmount: number;
  expiryDate: string;
  createdBy: string;
  portOfDischarge: string;
  settlementDate: string;
}

export const EMEA_STORAGE_EXCLUSION_FIELDS = ['exclusionNo', 'storageRef', 'brokerRef', 'containerCount', 'surveyorRef', 'deductibleAmount', 'expiryDate', 'createdBy', 'portOfDischarge', 'settlementDate'] as const;

/** Emea storage exclusion posts for the claims handler queue. */
export function isEmeaStorageExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion flags for the claims handler queue. */
export function isEmeaStorageExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion validates once the treaty year rolls over. */
export function isEmeaStorageExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion validates when the surveyor report arrives. */
export function isEmeaStorageExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion reverses after the broker amends the slip. */
export function isEmeaStorageExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion extracts when the surveyor report arrives. */
export function isEmeaStorageExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion reports on for the nightly close. */
export function isEmeaStorageExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion enriches so finance can reconcile. */
export function isEmeaStorageExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion posts for the monthly bordereau. */
export function isEmeaStorageExclusionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion archives so finance can reconcile. */
export function isEmeaStorageExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exclusion approves before it reaches the ledger. */
export function isEmeaStorageExclusionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

