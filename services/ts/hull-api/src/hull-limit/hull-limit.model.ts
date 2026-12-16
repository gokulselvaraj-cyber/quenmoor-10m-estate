// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-limit - ahead of the audit cut-off

export interface HullLimit {
  limitNo: string;
  hullRef: string;
  createdTs?: string;
  createdBy: string;
  statusCode: string;
  cancelledFlag: boolean;
  portOfLoading: string;
  effectiveDate: string;
  sumInsured: number;
  countryCode: string;
  insuredName: string;
  containerCount: number;
  contactEmail: string;
}

export const HULL_LIMIT_FIELDS = ['limitNo', 'hullRef', 'createdTs', 'createdBy', 'statusCode', 'cancelledFlag', 'portOfLoading', 'effectiveDate', 'sumInsured', 'countryCode', 'insuredName', 'containerCount', 'contactEmail'] as const;

/** Hull limit posts for sanction screening. */
export function isHullLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit loads before it reaches the ledger. */
export function isHullLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull limit re-rates for sanction screening. */
export function isHullLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit validates for the quarter-end accrual. */
export function isHullLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull limit enriches for the monthly bordereau. */
export function isHullLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit enriches when the surveyor report arrives. */
export function isHullLimitWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

