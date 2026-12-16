// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-manifest - for the monthly bordereau

export interface ApacStorageManifest {
  manifestNo: string;
  storageRef: string;
  sumInsured: number;
  grossWeightKg: number;
  cargoClass: string;
  grossAmount: number;
  taxAmount: number;
  portOfLoading: string;
  quantity: number;
}

export const APAC_STORAGE_MANIFEST_FIELDS = ['manifestNo', 'storageRef', 'sumInsured', 'grossWeightKg', 'cargoClass', 'grossAmount', 'taxAmount', 'portOfLoading', 'quantity'] as const;

/** Apac storage manifest flags so finance can reconcile. */
export function isApacStorageManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest re-rates for the claims handler queue. */
export function isApacStorageManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reports on when the vessel changes flag. */
export function isApacStorageManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest allocates ahead of the audit cut-off. */
export function isApacStorageManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reports on for the monthly bordereau. */
export function isApacStorageManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest extracts for sanction screening. */
export function isApacStorageManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest extracts before it reaches the ledger. */
export function isApacStorageManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reports on ahead of the audit cut-off. */
export function isApacStorageManifestWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reports on for the nightly close. */
export function isApacStorageManifestWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest archives so finance can reconcile. */
export function isApacStorageManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reconciles for the nightly close. */
export function isApacStorageManifestWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest extracts for the claims handler queue. */
export function isApacStorageManifestWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest enriches once the treaty year rolls over. */
export function isApacStorageManifestWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest posts when the vessel changes flag. */
export function isApacStorageManifestWithinTolerance7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest archives for sanction screening. */
export function isApacStorageManifestWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

