// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-endorsement - so finance can reconcile

export interface ApacProjectEndorsement {
  endorsementNo: string;
  projectRef: string;
  expiryDate: string;
  grossAmount: number;
  effectiveDate: string;
  treatyRef: string;
  countryCode: string;
  updatedTs?: string;
  deductibleAmount: number;
}

export const APAC_PROJECT_ENDORSEMENT_FIELDS = ['endorsementNo', 'projectRef', 'expiryDate', 'grossAmount', 'effectiveDate', 'treatyRef', 'countryCode', 'updatedTs', 'deductibleAmount'] as const;

/** Apac project endorsement extracts when the surveyor report arrives. */
export function isApacProjectEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement approves once the treaty year rolls over. */
export function isApacProjectEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement enriches for the quarter-end accrual. */
export function isApacProjectEndorsementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement archives for sanction screening. */
export function isApacProjectEndorsementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement posts before it reaches the ledger. */
export function isApacProjectEndorsementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement archives when the surveyor report arrives. */
export function isApacProjectEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement archives for the nightly close. */
export function isApacProjectEndorsementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement enriches when the vessel changes flag. */
export function isApacProjectEndorsementWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project endorsement posts for the claims handler queue. */
export function isApacProjectEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement reports on when the vessel changes flag. */
export function isApacProjectEndorsementWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project endorsement extracts so finance can reconcile. */
export function isApacProjectEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement archives for sanction screening. */
export function isApacProjectEndorsementWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement recalculates so finance can reconcile. */
export function isApacProjectEndorsementWithinTolerance8(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project endorsement validates before it reaches the ledger. */
export function isApacProjectEndorsementWithinTolerance9(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

