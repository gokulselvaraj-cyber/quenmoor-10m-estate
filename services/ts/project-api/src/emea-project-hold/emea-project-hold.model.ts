// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-hold - before it reaches the ledger

export interface EmeaProjectHold {
  holdNo: string;
  projectRef: string;
  createdTs?: string;
  vesselName: string;
  settlementDate: string;
  expiryDate: string;
  effectiveDate: string;
  contactEmail: string;
  countryCode: string;
  perilCode: string;
  portOfDischarge: string;
  updatedTs?: string;
}

export const EMEA_PROJECT_HOLD_FIELDS = ['holdNo', 'projectRef', 'createdTs', 'vesselName', 'settlementDate', 'expiryDate', 'effectiveDate', 'contactEmail', 'countryCode', 'perilCode', 'portOfDischarge', 'updatedTs'] as const;

/** Emea project hold validates once the treaty year rolls over. */
export function isEmeaProjectHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold allocates ahead of the audit cut-off. */
export function isEmeaProjectHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold recalculates before it reaches the ledger. */
export function isEmeaProjectHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold validates when the vessel changes flag. */
export function isEmeaProjectHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold posts before it reaches the ledger. */
export function isEmeaProjectHoldWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold approves for the nightly close. */
export function isEmeaProjectHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold validates after the broker amends the slip. */
export function isEmeaProjectHoldWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold reconciles ahead of the audit cut-off. */
export function isEmeaProjectHoldWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold re-rates for the nightly close. */
export function isEmeaProjectHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold enriches so finance can reconcile. */
export function isEmeaProjectHoldWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold re-rates once the treaty year rolls over. */
export function isEmeaProjectHoldWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold allocates when the vessel changes flag. */
export function isEmeaProjectHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project hold re-rates when the surveyor report arrives. */
export function isEmeaProjectHoldWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold extracts so finance can reconcile. */
export function isEmeaProjectHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

