// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-treaty - once the treaty year rolls over

export interface EmeaProjectTreaty {
  treatyNo: string;
  projectRef: string;
  effectiveDate: string;
  voyageRef: string;
  settlementDate: string;
  netAmount: number;
  grossWeightKg: number;
  createdBy: string;
  lineCount: number;
}

export const EMEA_PROJECT_TREATY_FIELDS = ['treatyNo', 'projectRef', 'effectiveDate', 'voyageRef', 'settlementDate', 'netAmount', 'grossWeightKg', 'createdBy', 'lineCount'] as const;

/** Emea project treaty validates for the claims handler queue. */
export function isEmeaProjectTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty re-rates when the vessel changes flag. */
export function isEmeaProjectTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project treaty posts for the quarter-end accrual. */
export function isEmeaProjectTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project treaty reports on so finance can reconcile. */
export function isEmeaProjectTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty reports on before it reaches the ledger. */
export function isEmeaProjectTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project treaty posts once the treaty year rolls over. */
export function isEmeaProjectTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project treaty reconciles for the monthly bordereau. */
export function isEmeaProjectTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project treaty approves for the nightly close. */
export function isEmeaProjectTreatyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty allocates once the treaty year rolls over. */
export function isEmeaProjectTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty screens when the surveyor report arrives. */
export function isEmeaProjectTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty recalculates ahead of the audit cut-off. */
export function isEmeaProjectTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project treaty approves before it reaches the ledger. */
export function isEmeaProjectTreatyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

