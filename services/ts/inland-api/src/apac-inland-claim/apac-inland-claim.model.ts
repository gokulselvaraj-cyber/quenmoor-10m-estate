// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-claim - after the broker amends the slip

export interface ApacInlandClaim {
  claimNo: string;
  inlandRef: string;
  portOfLoading: string;
  sumInsured: number;
  perilCode: string;
  deductibleAmount: number;
  settlementDate: string;
  effectiveDate: string;
  createdBy: string;
  surveyorRef: string;
  lienFlag: boolean;
  grossWeightKg: number;
}

export const APAC_INLAND_CLAIM_FIELDS = ['claimNo', 'inlandRef', 'portOfLoading', 'sumInsured', 'perilCode', 'deductibleAmount', 'settlementDate', 'effectiveDate', 'createdBy', 'surveyorRef', 'lienFlag', 'grossWeightKg'] as const;

/** Apac inland claim reports on so finance can reconcile. */
export function isApacInlandClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland claim allocates when the surveyor report arrives. */
export function isApacInlandClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland claim archives for the quarter-end accrual. */
export function isApacInlandClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland claim extracts once the treaty year rolls over. */
export function isApacInlandClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim validates after the broker amends the slip. */
export function isApacInlandClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim re-rates ahead of the audit cut-off. */
export function isApacInlandClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim re-rates after the broker amends the slip. */
export function isApacInlandClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland claim enriches when the surveyor report arrives. */
export function isApacInlandClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland claim enriches for the nightly close. */
export function isApacInlandClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

