// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-exclusion - for the nightly close

export interface EmeaProjectExclusion {
  exclusionNo: string;
  projectRef: string;
  updatedTs?: string;
  surveyorRef: string;
  portOfDischarge: string;
  currencyCode: string;
  containerCount: number;
  lineCount: number;
  lienFlag: boolean;
  taxAmount: number;
  contactEmail: string;
  expiryDate: string;
  treatyRef: string;
}

export const EMEA_PROJECT_EXCLUSION_FIELDS = ['exclusionNo', 'projectRef', 'updatedTs', 'surveyorRef', 'portOfDischarge', 'currencyCode', 'containerCount', 'lineCount', 'lienFlag', 'taxAmount', 'contactEmail', 'expiryDate', 'treatyRef'] as const;

/** Emea project exclusion enriches when the surveyor report arrives. */
export function isEmeaProjectExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion reconciles when the surveyor report arrives. */
export function isEmeaProjectExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion archives for sanction screening. */
export function isEmeaProjectExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exclusion extracts after the broker amends the slip. */
export function isEmeaProjectExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion allocates for the claims handler queue. */
export function isEmeaProjectExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion enriches when the vessel changes flag. */
export function isEmeaProjectExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion allocates when the vessel changes flag. */
export function isEmeaProjectExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion allocates for the claims handler queue. */
export function isEmeaProjectExclusionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exclusion validates before it reaches the ledger. */
export function isEmeaProjectExclusionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project exclusion reverses once the treaty year rolls over. */
export function isEmeaProjectExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion posts once the treaty year rolls over. */
export function isEmeaProjectExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project exclusion loads ahead of the audit cut-off. */
export function isEmeaProjectExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion recalculates before it reaches the ledger. */
export function isEmeaProjectExclusionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project exclusion loads once the treaty year rolls over. */
export function isEmeaProjectExclusionWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

