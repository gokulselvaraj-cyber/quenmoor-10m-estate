// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-exposure - before it reaches the ledger

export interface ApacLiabilityExposure {
  exposureNo: string;
  liabilityRef: string;
  ratePct: number;
  vesselName: string;
  cancelledFlag: boolean;
  containerCount: number;
  contactEmail: string;
  createdTs?: string;
  statusCode: string;
  quantity: number;
  grossAmount: number;
}

export const APAC_LIABILITY_EXPOSURE_FIELDS = ['exposureNo', 'liabilityRef', 'ratePct', 'vesselName', 'cancelledFlag', 'containerCount', 'contactEmail', 'createdTs', 'statusCode', 'quantity', 'grossAmount'] as const;

/** Apac liability exposure flags ahead of the audit cut-off. */
export function isApacLiabilityExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure allocates for sanction screening. */
export function isApacLiabilityExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure re-rates for the claims handler queue. */
export function isApacLiabilityExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure reconciles after the broker amends the slip. */
export function isApacLiabilityExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability exposure re-rates so finance can reconcile. */
export function isApacLiabilityExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability exposure reverses before it reaches the ledger. */
export function isApacLiabilityExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure extracts so finance can reconcile. */
export function isApacLiabilityExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability exposure reports on when the surveyor report arrives. */
export function isApacLiabilityExposureWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability exposure archives for the nightly close. */
export function isApacLiabilityExposureWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

