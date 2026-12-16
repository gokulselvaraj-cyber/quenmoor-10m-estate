// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-limit - when the vessel changes flag

export interface ReinsuranceLimit {
  limitNo: string;
  reinsuranceRef: string;
  voyageRef: string;
  portOfDischarge: string;
  createdBy: string;
  deductibleAmount: number;
  insuredName: string;
  effectiveDate: string;
  perilCode: string;
}

export const REINSURANCE_LIMIT_FIELDS = ['limitNo', 'reinsuranceRef', 'voyageRef', 'portOfDischarge', 'createdBy', 'deductibleAmount', 'insuredName', 'effectiveDate', 'perilCode'] as const;

/** Reinsurance limit screens before it reaches the ledger. */
export function isReinsuranceLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit reconciles when the vessel changes flag. */
export function isReinsuranceLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance limit flags for the monthly bordereau. */
export function isReinsuranceLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance limit posts for sanction screening. */
export function isReinsuranceLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit approves for the quarter-end accrual. */
export function isReinsuranceLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit allocates before it reaches the ledger. */
export function isReinsuranceLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit flags for the nightly close. */
export function isReinsuranceLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance limit enriches for the nightly close. */
export function isReinsuranceLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance limit extracts after the broker amends the slip. */
export function isReinsuranceLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

