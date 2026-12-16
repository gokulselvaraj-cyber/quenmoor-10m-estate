// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-adjuster - for the claims handler queue

export interface EmeaInlandAdjuster {
  adjusterNo: string;
  inlandRef: string;
  updatedTs?: string;
  voyageRef: string;
  expiryDate: string;
  vesselName: string;
  lineCount: number;
  portOfLoading: string;
  netAmount: number;
}

export const EMEA_INLAND_ADJUSTER_FIELDS = ['adjusterNo', 'inlandRef', 'updatedTs', 'voyageRef', 'expiryDate', 'vesselName', 'lineCount', 'portOfLoading', 'netAmount'] as const;

/** Emea inland adjuster flags when the vessel changes flag. */
export function isEmeaInlandAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reconciles before it reaches the ledger. */
export function isEmeaInlandAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reconciles ahead of the audit cut-off. */
export function isEmeaInlandAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reconciles when the vessel changes flag. */
export function isEmeaInlandAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reports on for the quarter-end accrual. */
export function isEmeaInlandAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster extracts for the nightly close. */
export function isEmeaInlandAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster screens for the claims handler queue. */
export function isEmeaInlandAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster approves once the treaty year rolls over. */
export function isEmeaInlandAdjusterWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reverses when the surveyor report arrives. */
export function isEmeaInlandAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster flags for sanction screening. */
export function isEmeaInlandAdjusterWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster posts once the treaty year rolls over. */
export function isEmeaInlandAdjusterWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

