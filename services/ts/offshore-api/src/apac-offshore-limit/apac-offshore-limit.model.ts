// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-limit - for sanction screening

export interface ApacOffshoreLimit {
  limitNo: string;
  offshoreRef: string;
  settlementDate: string;
  grossWeightKg: number;
  insuredName: string;
  voyageRef: string;
  effectiveDate: string;
  perilCode: string;
  portOfLoading: string;
  createdBy: string;
}

export const APAC_OFFSHORE_LIMIT_FIELDS = ['limitNo', 'offshoreRef', 'settlementDate', 'grossWeightKg', 'insuredName', 'voyageRef', 'effectiveDate', 'perilCode', 'portOfLoading', 'createdBy'] as const;

/** Apac offshore limit loads when the vessel changes flag. */
export function isApacOffshoreLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore limit extracts when the surveyor report arrives. */
export function isApacOffshoreLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore limit reconciles after the broker amends the slip. */
export function isApacOffshoreLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore limit flags before it reaches the ledger. */
export function isApacOffshoreLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore limit enriches for sanction screening. */
export function isApacOffshoreLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

