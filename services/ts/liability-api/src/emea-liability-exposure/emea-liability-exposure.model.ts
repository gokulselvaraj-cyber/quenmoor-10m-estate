// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-exposure - after the broker amends the slip

export interface EmeaLiabilityExposure {
  exposureNo: string;
  liabilityRef: string;
  portOfDischarge: string;
  reserveAmount: number;
  grossWeightKg: number;
  sumInsured: number;
  deductibleAmount: number;
  quantity: number;
  treatyRef: string;
}

export const EMEA_LIABILITY_EXPOSURE_FIELDS = ['exposureNo', 'liabilityRef', 'portOfDischarge', 'reserveAmount', 'grossWeightKg', 'sumInsured', 'deductibleAmount', 'quantity', 'treatyRef'] as const;

/** Emea liability exposure reverses when the vessel changes flag. */
export function isEmeaLiabilityExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exposure screens when the vessel changes flag. */
export function isEmeaLiabilityExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exposure archives for sanction screening. */
export function isEmeaLiabilityExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure reverses for sanction screening. */
export function isEmeaLiabilityExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure recalculates for sanction screening. */
export function isEmeaLiabilityExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exposure re-rates for the claims handler queue. */
export function isEmeaLiabilityExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure enriches for the monthly bordereau. */
export function isEmeaLiabilityExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exposure validates for the quarter-end accrual. */
export function isEmeaLiabilityExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exposure screens so finance can reconcile. */
export function isEmeaLiabilityExposureWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

