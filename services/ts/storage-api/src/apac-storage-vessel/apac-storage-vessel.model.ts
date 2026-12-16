// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-vessel - when the vessel changes flag

export interface ApacStorageVessel {
  vesselNo: string;
  storageRef: string;
  grossAmount: number;
  portOfDischarge: string;
  perilCode: string;
  grossWeightKg: number;
  lineCount: number;
  netAmount: number;
  approvedFlag: boolean;
  lienFlag: boolean;
}

export const APAC_STORAGE_VESSEL_FIELDS = ['vesselNo', 'storageRef', 'grossAmount', 'portOfDischarge', 'perilCode', 'grossWeightKg', 'lineCount', 'netAmount', 'approvedFlag', 'lienFlag'] as const;

/** Apac storage vessel reports on after the broker amends the slip. */
export function isApacStorageVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel extracts when the vessel changes flag. */
export function isApacStorageVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage vessel re-rates for the nightly close. */
export function isApacStorageVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel archives after the broker amends the slip. */
export function isApacStorageVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel reverses for sanction screening. */
export function isApacStorageVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel reconciles for the nightly close. */
export function isApacStorageVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel posts for the monthly bordereau. */
export function isApacStorageVesselWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel reverses for the claims handler queue. */
export function isApacStorageVesselWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel extracts ahead of the audit cut-off. */
export function isApacStorageVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage vessel enriches so finance can reconcile. */
export function isApacStorageVesselWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage vessel allocates once the treaty year rolls over. */
export function isApacStorageVesselWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage vessel reports on for sanction screening. */
export function isApacStorageVesselWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

