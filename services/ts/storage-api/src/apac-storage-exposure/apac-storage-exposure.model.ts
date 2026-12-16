// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-exposure - after the broker amends the slip

export interface ApacStorageExposure {
  exposureNo: string;
  storageRef: string;
  quantity: number;
  portOfDischarge: string;
  netAmount: number;
  priority: number;
  createdBy: string;
  statusCode: string;
  countryCode: string;
}

export const APAC_STORAGE_EXPOSURE_FIELDS = ['exposureNo', 'storageRef', 'quantity', 'portOfDischarge', 'netAmount', 'priority', 'createdBy', 'statusCode', 'countryCode'] as const;

/** Apac storage exposure reverses when the vessel changes flag. */
export function isApacStorageExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure allocates when the surveyor report arrives. */
export function isApacStorageExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure reconciles for the monthly bordereau. */
export function isApacStorageExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure reports on so finance can reconcile. */
export function isApacStorageExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure enriches once the treaty year rolls over. */
export function isApacStorageExposureWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exposure flags when the surveyor report arrives. */
export function isApacStorageExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exposure screens after the broker amends the slip. */
export function isApacStorageExposureWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure reverses for the claims handler queue. */
export function isApacStorageExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exposure approves after the broker amends the slip. */
export function isApacStorageExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure reports on after the broker amends the slip. */
export function isApacStorageExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure archives ahead of the audit cut-off. */
export function isApacStorageExposureWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exposure allocates once the treaty year rolls over. */
export function isApacStorageExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage exposure reports on for the nightly close. */
export function isApacStorageExposureWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

