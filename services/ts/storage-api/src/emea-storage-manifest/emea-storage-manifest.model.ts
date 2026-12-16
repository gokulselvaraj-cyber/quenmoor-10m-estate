// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-manifest - for sanction screening

export interface EmeaStorageManifest {
  manifestNo: string;
  storageRef: string;
  portOfDischarge: string;
  reserveAmount: number;
  surveyorRef: string;
  effectiveDate: string;
  createdBy: string;
  lineCount: number;
  expiryDate: string;
  grossWeightKg: number;
}

export const EMEA_STORAGE_MANIFEST_FIELDS = ['manifestNo', 'storageRef', 'portOfDischarge', 'reserveAmount', 'surveyorRef', 'effectiveDate', 'createdBy', 'lineCount', 'expiryDate', 'grossWeightKg'] as const;

/** Emea storage manifest loads when the surveyor report arrives. */
export function isEmeaStorageManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage manifest archives after the broker amends the slip. */
export function isEmeaStorageManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage manifest reconciles before it reaches the ledger. */
export function isEmeaStorageManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest screens for the nightly close. */
export function isEmeaStorageManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest enriches for the claims handler queue. */
export function isEmeaStorageManifestWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest archives when the vessel changes flag. */
export function isEmeaStorageManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage manifest reports on ahead of the audit cut-off. */
export function isEmeaStorageManifestWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest flags when the vessel changes flag. */
export function isEmeaStorageManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest archives for sanction screening. */
export function isEmeaStorageManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest posts for the monthly bordereau. */
export function isEmeaStorageManifestWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage manifest flags when the surveyor report arrives. */
export function isEmeaStorageManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage manifest re-rates when the vessel changes flag. */
export function isEmeaStorageManifestWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

