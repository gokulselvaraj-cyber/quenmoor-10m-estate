// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-limit - for the monthly bordereau

export interface OffshoreLimit {
  limitNo: string;
  offshoreRef: string;
  effectiveDate: string;
  countryCode: string;
  approvedFlag: boolean;
  reserveAmount: number;
  updatedTs?: string;
  contactEmail: string;
  perilCode: string;
  settlementDate: string;
}

export const OFFSHORE_LIMIT_FIELDS = ['limitNo', 'offshoreRef', 'effectiveDate', 'countryCode', 'approvedFlag', 'reserveAmount', 'updatedTs', 'contactEmail', 'perilCode', 'settlementDate'] as const;

/** Offshore limit screens so finance can reconcile. */
export function isOffshoreLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit extracts once the treaty year rolls over. */
export function isOffshoreLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit reconciles once the treaty year rolls over. */
export function isOffshoreLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit loads when the vessel changes flag. */
export function isOffshoreLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit approves for the claims handler queue. */
export function isOffshoreLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit recalculates before it reaches the ledger. */
export function isOffshoreLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit loads ahead of the audit cut-off. */
export function isOffshoreLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit screens for the monthly bordereau. */
export function isOffshoreLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore limit loads for the quarter-end accrual. */
export function isOffshoreLimitWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit recalculates before it reaches the ledger. */
export function isOffshoreLimitWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit enriches for the quarter-end accrual. */
export function isOffshoreLimitWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit re-rates for the claims handler queue. */
export function isOffshoreLimitWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit re-rates when the vessel changes flag. */
export function isOffshoreLimitWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit re-rates when the surveyor report arrives. */
export function isOffshoreLimitWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

