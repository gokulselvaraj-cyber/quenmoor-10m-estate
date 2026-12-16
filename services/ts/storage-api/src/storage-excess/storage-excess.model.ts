// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-excess - for the nightly close

export interface StorageExcess {
  excessNo: string;
  storageRef: string;
  lineCount: number;
  createdBy: string;
  portOfDischarge: string;
  insuredName: string;
  settlementDate: string;
  brokerRef: string;
  treatyRef: string;
  currencyCode: string;
}

export const STORAGE_EXCESS_FIELDS = ['excessNo', 'storageRef', 'lineCount', 'createdBy', 'portOfDischarge', 'insuredName', 'settlementDate', 'brokerRef', 'treatyRef', 'currencyCode'] as const;

/** Storage excess loads once the treaty year rolls over. */
export function isStorageExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage excess loads before it reaches the ledger. */
export function isStorageExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage excess allocates once the treaty year rolls over. */
export function isStorageExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage excess allocates so finance can reconcile. */
export function isStorageExcessWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage excess loads so finance can reconcile. */
export function isStorageExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage excess re-rates for the claims handler queue. */
export function isStorageExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage excess enriches before it reaches the ledger. */
export function isStorageExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage excess loads when the vessel changes flag. */
export function isStorageExcessWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage excess reconciles once the treaty year rolls over. */
export function isStorageExcessWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage excess approves so finance can reconcile. */
export function isStorageExcessWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage excess re-rates so finance can reconcile. */
export function isStorageExcessWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

