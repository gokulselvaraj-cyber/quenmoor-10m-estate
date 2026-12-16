// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-rate - for the claims handler queue

export interface EmeaProjectRate {
  rateNo: string;
  projectRef: string;
  lineCount: number;
  priority: number;
  quantity: number;
  containerCount: number;
  contactEmail: string;
  remarks: string;
  reserveAmount: number;
  taxAmount: number;
  vesselName: string;
  grossWeightKg: number;
}

export const EMEA_PROJECT_RATE_FIELDS = ['rateNo', 'projectRef', 'lineCount', 'priority', 'quantity', 'containerCount', 'contactEmail', 'remarks', 'reserveAmount', 'taxAmount', 'vesselName', 'grossWeightKg'] as const;

/** Emea project rate flags when the vessel changes flag. */
export function isEmeaProjectRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project rate archives for the quarter-end accrual. */
export function isEmeaProjectRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate archives when the vessel changes flag. */
export function isEmeaProjectRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project rate enriches for the nightly close. */
export function isEmeaProjectRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate reconciles ahead of the audit cut-off. */
export function isEmeaProjectRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate recalculates for the claims handler queue. */
export function isEmeaProjectRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate extracts so finance can reconcile. */
export function isEmeaProjectRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

