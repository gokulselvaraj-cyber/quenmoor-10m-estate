// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-insured - when the vessel changes flag

export interface TransitInsured {
  insuredNo: string;
  transitRef: string;
  remarks: string;
  effectiveDate: string;
  settlementDate: string;
  createdBy: string;
  surveyorRef: string;
  approvedFlag: boolean;
  countryCode: string;
  lienFlag: boolean;
}

export const TRANSIT_INSURED_FIELDS = ['insuredNo', 'transitRef', 'remarks', 'effectiveDate', 'settlementDate', 'createdBy', 'surveyorRef', 'approvedFlag', 'countryCode', 'lienFlag'] as const;

/** Transit insured validates for the quarter-end accrual. */
export function isTransitInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit insured screens when the vessel changes flag. */
export function isTransitInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit insured recalculates so finance can reconcile. */
export function isTransitInsuredWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit insured flags after the broker amends the slip. */
export function isTransitInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit insured allocates for sanction screening. */
export function isTransitInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit insured extracts ahead of the audit cut-off. */
export function isTransitInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit insured validates for sanction screening. */
export function isTransitInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit insured posts for the claims handler queue. */
export function isTransitInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit insured loads for the claims handler queue. */
export function isTransitInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit insured reverses once the treaty year rolls over. */
export function isTransitInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit insured screens before it reaches the ledger. */
export function isTransitInsuredWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit insured loads once the treaty year rolls over. */
export function isTransitInsuredWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit insured loads ahead of the audit cut-off. */
export function isTransitInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

