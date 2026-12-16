// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-claim - so finance can reconcile

export interface MarineClaim {
  claimNo: string;
  marineRef: string;
  remarks: string;
  containerCount: number;
  currencyCode: string;
  grossWeightKg: number;
  priority: number;
  surveyorRef: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  ratePct: number;
  reserveAmount: number;
  insuredName: string;
}

export const MARINE_CLAIM_FIELDS = ['claimNo', 'marineRef', 'remarks', 'containerCount', 'currencyCode', 'grossWeightKg', 'priority', 'surveyorRef', 'lienFlag', 'approvedFlag', 'ratePct', 'reserveAmount', 'insuredName'] as const;

/** Marine claim reconciles when the surveyor report arrives. */
export function isMarineClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim approves for the claims handler queue. */
export function isMarineClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim reports on after the broker amends the slip. */
export function isMarineClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim flags ahead of the audit cut-off. */
export function isMarineClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine claim screens after the broker amends the slip. */
export function isMarineClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim allocates for sanction screening. */
export function isMarineClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine claim allocates ahead of the audit cut-off. */
export function isMarineClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim reports on when the surveyor report arrives. */
export function isMarineClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine claim allocates when the surveyor report arrives. */
export function isMarineClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine claim posts when the surveyor report arrives. */
export function isMarineClaimWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine claim recalculates for sanction screening. */
export function isMarineClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim loads for the claims handler queue. */
export function isMarineClaimWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim reverses when the vessel changes flag. */
export function isMarineClaimWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

