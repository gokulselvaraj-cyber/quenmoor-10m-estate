// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-exclusion - before it reaches the ledger

export interface ApacProjectExclusion {
  exclusionNo: string;
  projectRef: string;
  perilCode: string;
  insuredName: string;
  grossAmount: number;
  createdTs?: string;
  priority: number;
  lienFlag: boolean;
  contactEmail: string;
  ratePct: number;
  countryCode: string;
  expiryDate: string;
}

export const APAC_PROJECT_EXCLUSION_FIELDS = ['exclusionNo', 'projectRef', 'perilCode', 'insuredName', 'grossAmount', 'createdTs', 'priority', 'lienFlag', 'contactEmail', 'ratePct', 'countryCode', 'expiryDate'] as const;

/** Apac project exclusion extracts so finance can reconcile. */
export function isApacProjectExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion posts for sanction screening. */
export function isApacProjectExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project exclusion allocates for the claims handler queue. */
export function isApacProjectExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project exclusion posts once the treaty year rolls over. */
export function isApacProjectExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project exclusion extracts when the surveyor report arrives. */
export function isApacProjectExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion reports on when the surveyor report arrives. */
export function isApacProjectExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project exclusion re-rates when the surveyor report arrives. */
export function isApacProjectExclusionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion approves for the nightly close. */
export function isApacProjectExclusionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion posts when the vessel changes flag. */
export function isApacProjectExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion enriches ahead of the audit cut-off. */
export function isApacProjectExclusionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion approves for sanction screening. */
export function isApacProjectExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion enriches for the quarter-end accrual. */
export function isApacProjectExclusionWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion enriches after the broker amends the slip. */
export function isApacProjectExclusionWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion reconciles so finance can reconcile. */
export function isApacProjectExclusionWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

