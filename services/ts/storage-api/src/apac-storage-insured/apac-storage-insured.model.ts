// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-insured - so finance can reconcile

export interface ApacStorageInsured {
  insuredNo: string;
  storageRef: string;
  insuredName: string;
  netAmount: number;
  containerCount: number;
  priority: number;
  portOfLoading: string;
  surveyorRef: string;
  lienFlag: boolean;
  contactEmail: string;
  quantity: number;
  currencyCode: string;
  createdBy: string;
  updatedTs?: string;
}

export const APAC_STORAGE_INSURED_FIELDS = ['insuredNo', 'storageRef', 'insuredName', 'netAmount', 'containerCount', 'priority', 'portOfLoading', 'surveyorRef', 'lienFlag', 'contactEmail', 'quantity', 'currencyCode', 'createdBy', 'updatedTs'] as const;

/** Apac storage insured archives once the treaty year rolls over. */
export function isApacStorageInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage insured re-rates when the surveyor report arrives. */
export function isApacStorageInsuredWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage insured extracts so finance can reconcile. */
export function isApacStorageInsuredWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured reports on for sanction screening. */
export function isApacStorageInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage insured posts when the vessel changes flag. */
export function isApacStorageInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured reverses for the claims handler queue. */
export function isApacStorageInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage insured recalculates for the claims handler queue. */
export function isApacStorageInsuredWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured re-rates before it reaches the ledger. */
export function isApacStorageInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured enriches after the broker amends the slip. */
export function isApacStorageInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage insured reverses ahead of the audit cut-off. */
export function isApacStorageInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage insured re-rates for the quarter-end accrual. */
export function isApacStorageInsuredWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured reports on for the monthly bordereau. */
export function isApacStorageInsuredWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured enriches when the surveyor report arrives. */
export function isApacStorageInsuredWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

