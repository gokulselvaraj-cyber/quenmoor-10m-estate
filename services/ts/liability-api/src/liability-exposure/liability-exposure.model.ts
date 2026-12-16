// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-exposure - when the vessel changes flag

export interface LiabilityExposure {
  exposureNo: string;
  liabilityRef: string;
  quantity: number;
  sumInsured: number;
  statusCode: string;
  perilCode: string;
  containerCount: number;
  settlementDate: string;
  portOfDischarge: string;
  treatyRef: string;
  grossAmount: number;
  countryCode: string;
}

export const LIABILITY_EXPOSURE_FIELDS = ['exposureNo', 'liabilityRef', 'quantity', 'sumInsured', 'statusCode', 'perilCode', 'containerCount', 'settlementDate', 'portOfDischarge', 'treatyRef', 'grossAmount', 'countryCode'] as const;

/** Liability exposure screens ahead of the audit cut-off. */
export function isLiabilityExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exposure reconciles when the surveyor report arrives. */
export function isLiabilityExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure reconciles when the surveyor report arrives. */
export function isLiabilityExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exposure flags for the monthly bordereau. */
export function isLiabilityExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability exposure reports on for the nightly close. */
export function isLiabilityExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability exposure recalculates once the treaty year rolls over. */
export function isLiabilityExposureWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exposure posts for the claims handler queue. */
export function isLiabilityExposureWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exposure reconciles after the broker amends the slip. */
export function isLiabilityExposureWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exposure reconciles for the quarter-end accrual. */
export function isLiabilityExposureWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability exposure extracts for the monthly bordereau. */
export function isLiabilityExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

