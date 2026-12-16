// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reserve - for sanction screening

export interface EmeaStorageReserve {
  reserveNo: string;
  storageRef: string;
  countryCode: string;
  voyageRef: string;
  updatedTs?: string;
  grossAmount: number;
  treatyRef: string;
  effectiveDate: string;
  contactEmail: string;
  quantity: number;
  grossWeightKg: number;
}

export const EMEA_STORAGE_RESERVE_FIELDS = ['reserveNo', 'storageRef', 'countryCode', 'voyageRef', 'updatedTs', 'grossAmount', 'treatyRef', 'effectiveDate', 'contactEmail', 'quantity', 'grossWeightKg'] as const;

/** Emea storage reserve recalculates once the treaty year rolls over. */
export function isEmeaStorageReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reserve approves for the nightly close. */
export function isEmeaStorageReserveWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reserve recalculates when the vessel changes flag. */
export function isEmeaStorageReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reserve recalculates for the quarter-end accrual. */
export function isEmeaStorageReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reserve screens once the treaty year rolls over. */
export function isEmeaStorageReserveWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reserve reverses for sanction screening. */
export function isEmeaStorageReserveWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

