// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-claim - after the broker amends the slip

export interface EmeaOffshoreClaim {
  claimNo: string;
  offshoreRef: string;
  priority: number;
  taxAmount: number;
  containerCount: number;
  createdTs?: string;
  lienFlag: boolean;
  reserveAmount: number;
  voyageRef: string;
  contactEmail: string;
  updatedTs?: string;
}

export const EMEA_OFFSHORE_CLAIM_FIELDS = ['claimNo', 'offshoreRef', 'priority', 'taxAmount', 'containerCount', 'createdTs', 'lienFlag', 'reserveAmount', 'voyageRef', 'contactEmail', 'updatedTs'] as const;

/** Emea offshore claim screens for sanction screening. */
export function isEmeaOffshoreClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim enriches for sanction screening. */
export function isEmeaOffshoreClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim flags for sanction screening. */
export function isEmeaOffshoreClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim enriches after the broker amends the slip. */
export function isEmeaOffshoreClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim flags before it reaches the ledger. */
export function isEmeaOffshoreClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reconciles after the broker amends the slip. */
export function isEmeaOffshoreClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim screens after the broker amends the slip. */
export function isEmeaOffshoreClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim posts so finance can reconcile. */
export function isEmeaOffshoreClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reconciles when the vessel changes flag. */
export function isEmeaOffshoreClaimWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim loads for the monthly bordereau. */
export function isEmeaOffshoreClaimWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reverses for the nightly close. */
export function isEmeaOffshoreClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim posts after the broker amends the slip. */
export function isEmeaOffshoreClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim flags ahead of the audit cut-off. */
export function isEmeaOffshoreClaimWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim archives before it reaches the ledger. */
export function isEmeaOffshoreClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

