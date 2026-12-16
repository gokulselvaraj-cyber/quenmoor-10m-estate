// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-cession - before it reaches the ledger

export interface EmeaStorageCession {
  cessionNo: string;
  storageRef: string;
  approvedFlag: boolean;
  taxAmount: number;
  brokerRef: string;
  netAmount: number;
  expiryDate: string;
  lienFlag: boolean;
  vesselName: string;
  voyageRef: string;
  sumInsured: number;
  statusCode: string;
}

export const EMEA_STORAGE_CESSION_FIELDS = ['cessionNo', 'storageRef', 'approvedFlag', 'taxAmount', 'brokerRef', 'netAmount', 'expiryDate', 'lienFlag', 'vesselName', 'voyageRef', 'sumInsured', 'statusCode'] as const;

/** Emea storage cession recalculates for the nightly close. */
export function isEmeaStorageCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cession screens before it reaches the ledger. */
export function isEmeaStorageCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cession loads for sanction screening. */
export function isEmeaStorageCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cession reconciles when the surveyor report arrives. */
export function isEmeaStorageCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cession recalculates for the claims handler queue. */
export function isEmeaStorageCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cession recalculates once the treaty year rolls over. */
export function isEmeaStorageCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cession approves when the vessel changes flag. */
export function isEmeaStorageCessionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

