// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-peril - before it reaches the ledger

export interface EmeaHullPeril {
  perilNo: string;
  hullRef: string;
  statusCode: string;
  createdBy: string;
  ratePct: number;
  settlementDate: string;
  perilCode: string;
  approvedFlag: boolean;
  currencyCode: string;
  contactEmail: string;
  effectiveDate: string;
  priority: number;
  insuredName: string;
  vesselName: string;
}

export const EMEA_HULL_PERIL_FIELDS = ['perilNo', 'hullRef', 'statusCode', 'createdBy', 'ratePct', 'settlementDate', 'perilCode', 'approvedFlag', 'currencyCode', 'contactEmail', 'effectiveDate', 'priority', 'insuredName', 'vesselName'] as const;

/** Emea hull peril recalculates so finance can reconcile. */
export function isEmeaHullPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril allocates when the vessel changes flag. */
export function isEmeaHullPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril allocates when the vessel changes flag. */
export function isEmeaHullPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull peril loads for the quarter-end accrual. */
export function isEmeaHullPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril loads for the nightly close. */
export function isEmeaHullPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril screens ahead of the audit cut-off. */
export function isEmeaHullPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril reconciles so finance can reconcile. */
export function isEmeaHullPerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull peril reverses so finance can reconcile. */
export function isEmeaHullPerilWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull peril recalculates when the surveyor report arrives. */
export function isEmeaHullPerilWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull peril approves so finance can reconcile. */
export function isEmeaHullPerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull peril loads for the quarter-end accrual. */
export function isEmeaHullPerilWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull peril re-rates once the treaty year rolls over. */
export function isEmeaHullPerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

