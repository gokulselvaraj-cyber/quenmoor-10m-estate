// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exposure - when the surveyor report arrives

export interface EmeaReinsuranceExposure {
  exposureNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  priority: number;
  lienFlag: boolean;
  remarks: string;
  portOfDischarge: string;
  treatyRef: string;
  brokerRef: string;
  grossWeightKg: number;
  createdTs?: string;
  portOfLoading: string;
}

export const EMEA_REINSURANCE_EXPOSURE_FIELDS = ['exposureNo', 'reinsuranceRef', 'settlementDate', 'priority', 'lienFlag', 'remarks', 'portOfDischarge', 'treatyRef', 'brokerRef', 'grossWeightKg', 'createdTs', 'portOfLoading'] as const;

/** Emea reinsurance exposure reports on when the surveyor report arrives. */
export function isEmeaReinsuranceExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure validates so finance can reconcile. */
export function isEmeaReinsuranceExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure enriches when the surveyor report arrives. */
export function isEmeaReinsuranceExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure archives for the claims handler queue. */
export function isEmeaReinsuranceExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure flags after the broker amends the slip. */
export function isEmeaReinsuranceExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure allocates so finance can reconcile. */
export function isEmeaReinsuranceExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure flags for the nightly close. */
export function isEmeaReinsuranceExposureWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure screens for the nightly close. */
export function isEmeaReinsuranceExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure flags for the monthly bordereau. */
export function isEmeaReinsuranceExposureWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

