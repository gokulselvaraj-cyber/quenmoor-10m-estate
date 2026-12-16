// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-deductible - ahead of the audit cut-off

export interface EmeaStorageDeductible {
  deductibleNo: string;
  storageRef: string;
  reserveAmount: number;
  portOfLoading: string;
  lineCount: number;
  cancelledFlag: boolean;
  expiryDate: string;
  deductibleAmount: number;
  netAmount: number;
}

export const EMEA_STORAGE_DEDUCTIBLE_FIELDS = ['deductibleNo', 'storageRef', 'reserveAmount', 'portOfLoading', 'lineCount', 'cancelledFlag', 'expiryDate', 'deductibleAmount', 'netAmount'] as const;

/** Emea storage deductible allocates when the vessel changes flag. */
export function isEmeaStorageDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible validates for the claims handler queue. */
export function isEmeaStorageDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible validates ahead of the audit cut-off. */
export function isEmeaStorageDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage deductible flags ahead of the audit cut-off. */
export function isEmeaStorageDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible recalculates for the monthly bordereau. */
export function isEmeaStorageDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible posts after the broker amends the slip. */
export function isEmeaStorageDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage deductible allocates after the broker amends the slip. */
export function isEmeaStorageDeductibleWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage deductible reconciles after the broker amends the slip. */
export function isEmeaStorageDeductibleWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage deductible archives after the broker amends the slip. */
export function isEmeaStorageDeductibleWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage deductible screens once the treaty year rolls over. */
export function isEmeaStorageDeductibleWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

