// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-vessel - for the nightly close

export interface EmeaStorageVessel {
  vesselNo: string;
  storageRef: string;
  grossWeightKg: number;
  createdBy: string;
  perilCode: string;
  currencyCode: string;
  quantity: number;
  createdTs?: string;
  statusCode: string;
  expiryDate: string;
  reserveAmount: number;
}

export const EMEA_STORAGE_VESSEL_FIELDS = ['vesselNo', 'storageRef', 'grossWeightKg', 'createdBy', 'perilCode', 'currencyCode', 'quantity', 'createdTs', 'statusCode', 'expiryDate', 'reserveAmount'] as const;

/** Emea storage vessel enriches so finance can reconcile. */
export function isEmeaStorageVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage vessel flags once the treaty year rolls over. */
export function isEmeaStorageVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage vessel validates before it reaches the ledger. */
export function isEmeaStorageVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage vessel approves when the surveyor report arrives. */
export function isEmeaStorageVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

