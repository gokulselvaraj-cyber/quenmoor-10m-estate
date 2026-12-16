// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-claim - after the broker amends the slip

export interface EmeaCargoClaim {
  claimNo: string;
  cargoRef: string;
  remarks: string;
  grossWeightKg: number;
  contactEmail: string;
  cargoClass: string;
  reserveAmount: number;
  netAmount: number;
  lineCount: number;
  approvedFlag: boolean;
  statusCode: string;
  vesselName: string;
}

export const EMEA_CARGO_CLAIM_FIELDS = ['claimNo', 'cargoRef', 'remarks', 'grossWeightKg', 'contactEmail', 'cargoClass', 'reserveAmount', 'netAmount', 'lineCount', 'approvedFlag', 'statusCode', 'vesselName'] as const;

/** Emea cargo claim recalculates after the broker amends the slip. */
export function isEmeaCargoClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim approves for the claims handler queue. */
export function isEmeaCargoClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim screens ahead of the audit cut-off. */
export function isEmeaCargoClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim reconciles once the treaty year rolls over. */
export function isEmeaCargoClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim loads for the claims handler queue. */
export function isEmeaCargoClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim flags ahead of the audit cut-off. */
export function isEmeaCargoClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim flags ahead of the audit cut-off. */
export function isEmeaCargoClaimWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim recalculates for the nightly close. */
export function isEmeaCargoClaimWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim posts before it reaches the ledger. */
export function isEmeaCargoClaimWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim re-rates for the quarter-end accrual. */
export function isEmeaCargoClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim reverses after the broker amends the slip. */
export function isEmeaCargoClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim loads for the quarter-end accrual. */
export function isEmeaCargoClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim enriches for the claims handler queue. */
export function isEmeaCargoClaimWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim extracts for the nightly close. */
export function isEmeaCargoClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim archives for the nightly close. */
export function isEmeaCargoClaimWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

