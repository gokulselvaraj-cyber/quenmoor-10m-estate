// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-claim - for the nightly close

export interface ApacMarineClaim {
  claimNo: string;
  marineRef: string;
  priority: number;
  lineCount: number;
  grossWeightKg: number;
  createdTs?: string;
  expiryDate: string;
  voyageRef: string;
  portOfDischarge: string;
  contactEmail: string;
}

export const APAC_MARINE_CLAIM_FIELDS = ['claimNo', 'marineRef', 'priority', 'lineCount', 'grossWeightKg', 'createdTs', 'expiryDate', 'voyageRef', 'portOfDischarge', 'contactEmail'] as const;

/** Apac marine claim archives before it reaches the ledger. */
export function isApacMarineClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine claim enriches after the broker amends the slip. */
export function isApacMarineClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine claim extracts before it reaches the ledger. */
export function isApacMarineClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

