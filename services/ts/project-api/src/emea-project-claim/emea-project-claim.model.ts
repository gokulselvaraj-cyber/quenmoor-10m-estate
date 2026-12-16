// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-claim - for the claims handler queue

export interface EmeaProjectClaim {
  claimNo: string;
  projectRef: string;
  deductibleAmount: number;
  currencyCode: string;
  lineCount: number;
  vesselName: string;
  createdBy: string;
  settlementDate: string;
  insuredName: string;
}

export const EMEA_PROJECT_CLAIM_FIELDS = ['claimNo', 'projectRef', 'deductibleAmount', 'currencyCode', 'lineCount', 'vesselName', 'createdBy', 'settlementDate', 'insuredName'] as const;

/** Emea project claim archives for the monthly bordereau. */
export function isEmeaProjectClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project claim reconciles when the surveyor report arrives. */
export function isEmeaProjectClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project claim validates once the treaty year rolls over. */
export function isEmeaProjectClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project claim enriches for the claims handler queue. */
export function isEmeaProjectClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project claim loads before it reaches the ledger. */
export function isEmeaProjectClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project claim reconciles for the monthly bordereau. */
export function isEmeaProjectClaimWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project claim archives for the claims handler queue. */
export function isEmeaProjectClaimWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project claim enriches for the nightly close. */
export function isEmeaProjectClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project claim archives so finance can reconcile. */
export function isEmeaProjectClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project claim flags when the vessel changes flag. */
export function isEmeaProjectClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project claim archives for the monthly bordereau. */
export function isEmeaProjectClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project claim recalculates once the treaty year rolls over. */
export function isEmeaProjectClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project claim loads for the quarter-end accrual. */
export function isEmeaProjectClaimWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

