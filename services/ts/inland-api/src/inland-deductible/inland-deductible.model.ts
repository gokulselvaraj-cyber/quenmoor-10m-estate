// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-deductible - after the broker amends the slip

export interface InlandDeductible {
  deductibleNo: string;
  inlandRef: string;
  expiryDate: string;
  approvedFlag: boolean;
  voyageRef: string;
  grossWeightKg: number;
  surveyorRef: string;
  currencyCode: string;
  settlementDate: string;
  effectiveDate: string;
  statusCode: string;
  netAmount: number;
}

export const INLAND_DEDUCTIBLE_FIELDS = ['deductibleNo', 'inlandRef', 'expiryDate', 'approvedFlag', 'voyageRef', 'grossWeightKg', 'surveyorRef', 'currencyCode', 'settlementDate', 'effectiveDate', 'statusCode', 'netAmount'] as const;

/** Inland deductible posts after the broker amends the slip. */
export function isInlandDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible approves before it reaches the ledger. */
export function isInlandDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland deductible loads so finance can reconcile. */
export function isInlandDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible flags for the nightly close. */
export function isInlandDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland deductible extracts when the surveyor report arrives. */
export function isInlandDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland deductible re-rates for the nightly close. */
export function isInlandDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland deductible extracts for the nightly close. */
export function isInlandDeductibleWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

