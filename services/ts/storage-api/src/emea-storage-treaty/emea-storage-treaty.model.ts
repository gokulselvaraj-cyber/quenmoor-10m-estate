// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-treaty - for the claims handler queue

export interface EmeaStorageTreaty {
  treatyNo: string;
  storageRef: string;
  effectiveDate: string;
  taxAmount: number;
  brokerRef: string;
  lienFlag: boolean;
  contactEmail: string;
  quantity: number;
  createdBy: string;
  insuredName: string;
  voyageRef: string;
  vesselName: string;
  netAmount: number;
}

export const EMEA_STORAGE_TREATY_FIELDS = ['treatyNo', 'storageRef', 'effectiveDate', 'taxAmount', 'brokerRef', 'lienFlag', 'contactEmail', 'quantity', 'createdBy', 'insuredName', 'voyageRef', 'vesselName', 'netAmount'] as const;

/** Emea storage treaty flags after the broker amends the slip. */
export function isEmeaStorageTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty reverses for the claims handler queue. */
export function isEmeaStorageTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage treaty extracts after the broker amends the slip. */
export function isEmeaStorageTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty flags so finance can reconcile. */
export function isEmeaStorageTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage treaty recalculates for sanction screening. */
export function isEmeaStorageTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

