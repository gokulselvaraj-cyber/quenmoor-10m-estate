// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-exposure - for the monthly bordereau

export interface EmeaStorageExposure {
  exposureNo: string;
  storageRef: string;
  grossAmount: number;
  ratePct: number;
  quantity: number;
  settlementDate: string;
  cancelledFlag: boolean;
  portOfLoading: string;
  brokerRef: string;
  expiryDate: string;
  createdBy: string;
  voyageRef: string;
}

export const EMEA_STORAGE_EXPOSURE_FIELDS = ['exposureNo', 'storageRef', 'grossAmount', 'ratePct', 'quantity', 'settlementDate', 'cancelledFlag', 'portOfLoading', 'brokerRef', 'expiryDate', 'createdBy', 'voyageRef'] as const;

/** Emea storage exposure posts before it reaches the ledger. */
export function isEmeaStorageExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exposure reports on for the claims handler queue. */
export function isEmeaStorageExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exposure extracts for sanction screening. */
export function isEmeaStorageExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exposure allocates ahead of the audit cut-off. */
export function isEmeaStorageExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure flags before it reaches the ledger. */
export function isEmeaStorageExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure archives when the vessel changes flag. */
export function isEmeaStorageExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exposure posts when the vessel changes flag. */
export function isEmeaStorageExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage exposure flags ahead of the audit cut-off. */
export function isEmeaStorageExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure reports on once the treaty year rolls over. */
export function isEmeaStorageExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure extracts for sanction screening. */
export function isEmeaStorageExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure reverses so finance can reconcile. */
export function isEmeaStorageExposureWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure reverses once the treaty year rolls over. */
export function isEmeaStorageExposureWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure archives ahead of the audit cut-off. */
export function isEmeaStorageExposureWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure screens for the nightly close. */
export function isEmeaStorageExposureWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

