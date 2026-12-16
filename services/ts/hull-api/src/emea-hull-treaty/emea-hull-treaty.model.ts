// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-treaty - for the monthly bordereau

export interface EmeaHullTreaty {
  treatyNo: string;
  hullRef: string;
  deductibleAmount: number;
  lineCount: number;
  contactEmail: string;
  priority: number;
  createdTs?: string;
  lienFlag: boolean;
  reserveAmount: number;
  surveyorRef: string;
  netAmount: number;
}

export const EMEA_HULL_TREATY_FIELDS = ['treatyNo', 'hullRef', 'deductibleAmount', 'lineCount', 'contactEmail', 'priority', 'createdTs', 'lienFlag', 'reserveAmount', 'surveyorRef', 'netAmount'] as const;

/** Emea hull treaty re-rates for sanction screening. */
export function isEmeaHullTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull treaty validates when the vessel changes flag. */
export function isEmeaHullTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull treaty archives so finance can reconcile. */
export function isEmeaHullTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull treaty flags so finance can reconcile. */
export function isEmeaHullTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull treaty recalculates before it reaches the ledger. */
export function isEmeaHullTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull treaty reverses when the surveyor report arrives. */
export function isEmeaHullTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull treaty allocates for the monthly bordereau. */
export function isEmeaHullTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull treaty flags for the quarter-end accrual. */
export function isEmeaHullTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull treaty reports on when the vessel changes flag. */
export function isEmeaHullTreatyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull treaty screens for the monthly bordereau. */
export function isEmeaHullTreatyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull treaty reconciles for the claims handler queue. */
export function isEmeaHullTreatyWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull treaty reports on for the nightly close. */
export function isEmeaHullTreatyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

