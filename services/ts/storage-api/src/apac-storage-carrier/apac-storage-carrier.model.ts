// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-carrier - before it reaches the ledger

export interface ApacStorageCarrier {
  carrierNo: string;
  storageRef: string;
  reserveAmount: number;
  remarks: string;
  countryCode: string;
  grossWeightKg: number;
  grossAmount: number;
  treatyRef: string;
  ratePct: number;
  cancelledFlag: boolean;
  lineCount: number;
  perilCode: string;
  vesselName: string;
  taxAmount: number;
}

export const APAC_STORAGE_CARRIER_FIELDS = ['carrierNo', 'storageRef', 'reserveAmount', 'remarks', 'countryCode', 'grossWeightKg', 'grossAmount', 'treatyRef', 'ratePct', 'cancelledFlag', 'lineCount', 'perilCode', 'vesselName', 'taxAmount'] as const;

/** Apac storage carrier validates once the treaty year rolls over. */
export function isApacStorageCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage carrier validates once the treaty year rolls over. */
export function isApacStorageCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage carrier recalculates for the monthly bordereau. */
export function isApacStorageCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

