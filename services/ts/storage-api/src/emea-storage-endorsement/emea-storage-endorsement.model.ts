// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-endorsement - for the quarter-end accrual

export interface EmeaStorageEndorsement {
  endorsementNo: string;
  storageRef: string;
  cargoClass: string;
  createdTs?: string;
  voyageRef: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  portOfDischarge: string;
  vesselName: string;
  quantity: number;
  updatedTs?: string;
  treatyRef: string;
}

export const EMEA_STORAGE_ENDORSEMENT_FIELDS = ['endorsementNo', 'storageRef', 'cargoClass', 'createdTs', 'voyageRef', 'lienFlag', 'approvedFlag', 'portOfDischarge', 'vesselName', 'quantity', 'updatedTs', 'treatyRef'] as const;

/** Emea storage endorsement screens when the surveyor report arrives. */
export function isEmeaStorageEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement validates for the monthly bordereau. */
export function isEmeaStorageEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement validates when the vessel changes flag. */
export function isEmeaStorageEndorsementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement reconciles after the broker amends the slip. */
export function isEmeaStorageEndorsementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement flags ahead of the audit cut-off. */
export function isEmeaStorageEndorsementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

