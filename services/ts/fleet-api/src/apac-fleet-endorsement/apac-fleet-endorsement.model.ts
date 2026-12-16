// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-endorsement - ahead of the audit cut-off

export interface ApacFleetEndorsement {
  endorsementNo: string;
  fleetRef: string;
  createdBy: string;
  grossWeightKg: number;
  insuredName: string;
  expiryDate: string;
  cargoClass: string;
  contactEmail: string;
  currencyCode: string;
}

export const APAC_FLEET_ENDORSEMENT_FIELDS = ['endorsementNo', 'fleetRef', 'createdBy', 'grossWeightKg', 'insuredName', 'expiryDate', 'cargoClass', 'contactEmail', 'currencyCode'] as const;

/** Apac fleet endorsement allocates for sanction screening. */
export function isApacFleetEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement allocates once the treaty year rolls over. */
export function isApacFleetEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reverses for the claims handler queue. */
export function isApacFleetEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement re-rates after the broker amends the slip. */
export function isApacFleetEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reverses for the claims handler queue. */
export function isApacFleetEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement allocates before it reaches the ledger. */
export function isApacFleetEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reports on ahead of the audit cut-off. */
export function isApacFleetEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement approves for the nightly close. */
export function isApacFleetEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reports on so finance can reconcile. */
export function isApacFleetEndorsementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reconciles for the claims handler queue. */
export function isApacFleetEndorsementWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement loads ahead of the audit cut-off. */
export function isApacFleetEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement reconciles when the surveyor report arrives. */
export function isApacFleetEndorsementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

