// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-exposure - so finance can reconcile

export interface ApacReinsuranceExposure {
  exposureNo: string;
  reinsuranceRef: string;
  currencyCode: string;
  remarks: string;
  createdTs?: string;
  perilCode: string;
  insuredName: string;
  expiryDate: string;
  ratePct: number;
  netAmount: number;
  brokerRef: string;
  voyageRef: string;
  taxAmount: number;
}

export const APAC_REINSURANCE_EXPOSURE_FIELDS = ['exposureNo', 'reinsuranceRef', 'currencyCode', 'remarks', 'createdTs', 'perilCode', 'insuredName', 'expiryDate', 'ratePct', 'netAmount', 'brokerRef', 'voyageRef', 'taxAmount'] as const;

/** Apac reinsurance exposure reverses for the nightly close. */
export function isApacReinsuranceExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure reports on when the surveyor report arrives. */
export function isApacReinsuranceExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure loads when the vessel changes flag. */
export function isApacReinsuranceExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance exposure approves for sanction screening. */
export function isApacReinsuranceExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

