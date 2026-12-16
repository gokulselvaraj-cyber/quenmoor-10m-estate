// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-exclusion - ahead of the audit cut-off

export interface ApacInlandExclusion {
  exclusionNo: string;
  inlandRef: string;
  treatyRef: string;
  voyageRef: string;
  expiryDate: string;
  createdTs?: string;
  currencyCode: string;
  deductibleAmount: number;
  reserveAmount: number;
  portOfLoading: string;
  ratePct: number;
  contactEmail: string;
}

export const APAC_INLAND_EXCLUSION_FIELDS = ['exclusionNo', 'inlandRef', 'treatyRef', 'voyageRef', 'expiryDate', 'createdTs', 'currencyCode', 'deductibleAmount', 'reserveAmount', 'portOfLoading', 'ratePct', 'contactEmail'] as const;

/** Apac inland exclusion reverses when the vessel changes flag. */
export function isApacInlandExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion reports on for the quarter-end accrual. */
export function isApacInlandExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland exclusion archives after the broker amends the slip. */
export function isApacInlandExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

