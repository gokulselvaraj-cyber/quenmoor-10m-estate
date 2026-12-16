// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-exposure - for the claims handler queue

export interface EmeaHullExposure {
  exposureNo: string;
  hullRef: string;
  createdTs?: string;
  vesselName: string;
  lineCount: number;
  deductibleAmount: number;
  taxAmount: number;
  countryCode: string;
  netAmount: number;
  createdBy: string;
}

export const EMEA_HULL_EXPOSURE_FIELDS = ['exposureNo', 'hullRef', 'createdTs', 'vesselName', 'lineCount', 'deductibleAmount', 'taxAmount', 'countryCode', 'netAmount', 'createdBy'] as const;

/** Emea hull exposure approves for the quarter-end accrual. */
export function isEmeaHullExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure posts once the treaty year rolls over. */
export function isEmeaHullExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exposure flags so finance can reconcile. */
export function isEmeaHullExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exposure flags after the broker amends the slip. */
export function isEmeaHullExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exposure approves for the monthly bordereau. */
export function isEmeaHullExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exposure enriches after the broker amends the slip. */
export function isEmeaHullExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exposure validates ahead of the audit cut-off. */
export function isEmeaHullExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure loads for the monthly bordereau. */
export function isEmeaHullExposureWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exposure reconciles when the surveyor report arrives. */
export function isEmeaHullExposureWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

