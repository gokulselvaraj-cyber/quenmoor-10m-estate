// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-exclusion - after the broker amends the slip

export interface ApacStorageExclusion {
  exclusionNo: string;
  storageRef: string;
  currencyCode: string;
  surveyorRef: string;
  contactEmail: string;
  containerCount: number;
  approvedFlag: boolean;
  createdTs?: string;
  ratePct: number;
  grossAmount: number;
  settlementDate: string;
  sumInsured: number;
  voyageRef: string;
  updatedTs?: string;
}

export const APAC_STORAGE_EXCLUSION_FIELDS = ['exclusionNo', 'storageRef', 'currencyCode', 'surveyorRef', 'contactEmail', 'containerCount', 'approvedFlag', 'createdTs', 'ratePct', 'grossAmount', 'settlementDate', 'sumInsured', 'voyageRef', 'updatedTs'] as const;

/** Apac storage exclusion archives for the claims handler queue. */
export function isApacStorageExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion recalculates for the claims handler queue. */
export function isApacStorageExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion archives before it reaches the ledger. */
export function isApacStorageExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion archives ahead of the audit cut-off. */
export function isApacStorageExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion reverses for the monthly bordereau. */
export function isApacStorageExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion allocates when the vessel changes flag. */
export function isApacStorageExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion recalculates when the surveyor report arrives. */
export function isApacStorageExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion archives for the monthly bordereau. */
export function isApacStorageExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion flags after the broker amends the slip. */
export function isApacStorageExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion flags once the treaty year rolls over. */
export function isApacStorageExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion reconciles for sanction screening. */
export function isApacStorageExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion validates when the surveyor report arrives. */
export function isApacStorageExclusionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion screens when the vessel changes flag. */
export function isApacStorageExclusionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exclusion validates before it reaches the ledger. */
export function isApacStorageExclusionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

