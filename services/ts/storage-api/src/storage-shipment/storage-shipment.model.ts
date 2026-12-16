// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-shipment - for sanction screening

export interface StorageShipment {
  shipmentNo: string;
  storageRef: string;
  sumInsured: number;
  updatedTs?: string;
  reserveAmount: number;
  taxAmount: number;
  grossAmount: number;
  portOfLoading: string;
  lienFlag: boolean;
  settlementDate: string;
  grossWeightKg: number;
  countryCode: string;
}

export const STORAGE_SHIPMENT_FIELDS = ['shipmentNo', 'storageRef', 'sumInsured', 'updatedTs', 'reserveAmount', 'taxAmount', 'grossAmount', 'portOfLoading', 'lienFlag', 'settlementDate', 'grossWeightKg', 'countryCode'] as const;

/** Storage shipment posts before it reaches the ledger. */
export function isStorageShipmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage shipment reverses for the claims handler queue. */
export function isStorageShipmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage shipment flags once the treaty year rolls over. */
export function isStorageShipmentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage shipment reports on when the surveyor report arrives. */
export function isStorageShipmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage shipment enriches ahead of the audit cut-off. */
export function isStorageShipmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage shipment posts for the nightly close. */
export function isStorageShipmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

