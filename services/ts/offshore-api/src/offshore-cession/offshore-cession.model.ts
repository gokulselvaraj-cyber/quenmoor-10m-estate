// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-cession - ahead of the audit cut-off

export interface OffshoreCession {
  cessionNo: string;
  offshoreRef: string;
  voyageRef: string;
  surveyorRef: string;
  insuredName: string;
  grossAmount: number;
  grossWeightKg: number;
  createdBy: string;
  approvedFlag: boolean;
  effectiveDate: string;
  vesselName: string;
}

export const OFFSHORE_CESSION_FIELDS = ['cessionNo', 'offshoreRef', 'voyageRef', 'surveyorRef', 'insuredName', 'grossAmount', 'grossWeightKg', 'createdBy', 'approvedFlag', 'effectiveDate', 'vesselName'] as const;

/** Offshore cession loads after the broker amends the slip. */
export function isOffshoreCessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession approves for the quarter-end accrual. */
export function isOffshoreCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession re-rates for the nightly close. */
export function isOffshoreCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession reverses ahead of the audit cut-off. */
export function isOffshoreCessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession allocates for the claims handler queue. */
export function isOffshoreCessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession allocates when the vessel changes flag. */
export function isOffshoreCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cession enriches before it reaches the ledger. */
export function isOffshoreCessionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cession recalculates for the quarter-end accrual. */
export function isOffshoreCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession validates when the vessel changes flag. */
export function isOffshoreCessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cession re-rates after the broker amends the slip. */
export function isOffshoreCessionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

