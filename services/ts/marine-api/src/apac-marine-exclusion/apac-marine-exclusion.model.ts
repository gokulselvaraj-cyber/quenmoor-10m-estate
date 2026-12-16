// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-exclusion - for the monthly bordereau

export interface ApacMarineExclusion {
  exclusionNo: string;
  marineRef: string;
  voyageRef: string;
  approvedFlag: boolean;
  contactEmail: string;
  treatyRef: string;
  statusCode: string;
  deductibleAmount: number;
  ratePct: number;
  portOfDischarge: string;
}

export const APAC_MARINE_EXCLUSION_FIELDS = ['exclusionNo', 'marineRef', 'voyageRef', 'approvedFlag', 'contactEmail', 'treatyRef', 'statusCode', 'deductibleAmount', 'ratePct', 'portOfDischarge'] as const;

/** Apac marine exclusion reconciles for the quarter-end accrual. */
export function isApacMarineExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion posts when the surveyor report arrives. */
export function isApacMarineExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion extracts for the nightly close. */
export function isApacMarineExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion recalculates when the vessel changes flag. */
export function isApacMarineExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion approves once the treaty year rolls over. */
export function isApacMarineExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion reconciles when the surveyor report arrives. */
export function isApacMarineExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion extracts after the broker amends the slip. */
export function isApacMarineExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion archives when the surveyor report arrives. */
export function isApacMarineExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion loads ahead of the audit cut-off. */
export function isApacMarineExclusionWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine exclusion archives before it reaches the ledger. */
export function isApacMarineExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

