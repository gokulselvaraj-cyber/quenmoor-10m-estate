// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-manifest - for the monthly bordereau

export interface StorageManifest {
  manifestNo: string;
  storageRef: string;
  cargoClass: string;
  surveyorRef: string;
  remarks: string;
  netAmount: number;
  countryCode: string;
  quantity: number;
  createdBy: string;
  reserveAmount: number;
  grossWeightKg: number;
  grossAmount: number;
  ratePct: number;
}

export const STORAGE_MANIFEST_FIELDS = ['manifestNo', 'storageRef', 'cargoClass', 'surveyorRef', 'remarks', 'netAmount', 'countryCode', 'quantity', 'createdBy', 'reserveAmount', 'grossWeightKg', 'grossAmount', 'ratePct'] as const;

/** Storage manifest loads for the claims handler queue. */
export function isStorageManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest loads for the claims handler queue. */
export function isStorageManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest loads when the surveyor report arrives. */
export function isStorageManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage manifest approves so finance can reconcile. */
export function isStorageManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage manifest enriches so finance can reconcile. */
export function isStorageManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest recalculates for the monthly bordereau. */
export function isStorageManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest screens for the monthly bordereau. */
export function isStorageManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest approves once the treaty year rolls over. */
export function isStorageManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest flags so finance can reconcile. */
export function isStorageManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage manifest re-rates when the vessel changes flag. */
export function isStorageManifestWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest extracts after the broker amends the slip. */
export function isStorageManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest re-rates when the vessel changes flag. */
export function isStorageManifestWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage manifest validates for the quarter-end accrual. */
export function isStorageManifestWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

