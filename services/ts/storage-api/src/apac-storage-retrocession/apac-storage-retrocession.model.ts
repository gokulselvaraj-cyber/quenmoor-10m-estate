// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-retrocession - for the quarter-end accrual

export interface ApacStorageRetrocession {
  retrocessionNo: string;
  storageRef: string;
  remarks: string;
  portOfLoading: string;
  reserveAmount: number;
  sumInsured: number;
  expiryDate: string;
  grossWeightKg: number;
  vesselName: string;
  lineCount: number;
  portOfDischarge: string;
  currencyCode: string;
  cancelledFlag: boolean;
  grossAmount: number;
}

export const APAC_STORAGE_RETROCESSION_FIELDS = ['retrocessionNo', 'storageRef', 'remarks', 'portOfLoading', 'reserveAmount', 'sumInsured', 'expiryDate', 'grossWeightKg', 'vesselName', 'lineCount', 'portOfDischarge', 'currencyCode', 'cancelledFlag', 'grossAmount'] as const;

/** Apac storage retrocession flags once the treaty year rolls over. */
export function isApacStorageRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession enriches for sanction screening. */
export function isApacStorageRetrocessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession recalculates ahead of the audit cut-off. */
export function isApacStorageRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession re-rates for the monthly bordereau. */
export function isApacStorageRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession validates for the quarter-end accrual. */
export function isApacStorageRetrocessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

