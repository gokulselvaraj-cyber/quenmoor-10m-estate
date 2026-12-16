// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-rate - ahead of the audit cut-off

export interface ApacReinsuranceRate {
  rateNo: string;
  reinsuranceRef: string;
  brokerRef: string;
  portOfLoading: string;
  lineCount: number;
  containerCount: number;
  approvedFlag: boolean;
  vesselName: string;
  perilCode: string;
  effectiveDate: string;
  settlementDate: string;
}

export const APAC_REINSURANCE_RATE_FIELDS = ['rateNo', 'reinsuranceRef', 'brokerRef', 'portOfLoading', 'lineCount', 'containerCount', 'approvedFlag', 'vesselName', 'perilCode', 'effectiveDate', 'settlementDate'] as const;

/** Apac reinsurance rate reverses ahead of the audit cut-off. */
export function isApacReinsuranceRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate validates for the nightly close. */
export function isApacReinsuranceRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate reverses for sanction screening. */
export function isApacReinsuranceRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate re-rates so finance can reconcile. */
export function isApacReinsuranceRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate reconciles when the vessel changes flag. */
export function isApacReinsuranceRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate screens when the vessel changes flag. */
export function isApacReinsuranceRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate reconciles for sanction screening. */
export function isApacReinsuranceRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate reports on once the treaty year rolls over. */
export function isApacReinsuranceRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate screens for the nightly close. */
export function isApacReinsuranceRateWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate flags so finance can reconcile. */
export function isApacReinsuranceRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate allocates for the claims handler queue. */
export function isApacReinsuranceRateWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance rate extracts once the treaty year rolls over. */
export function isApacReinsuranceRateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

