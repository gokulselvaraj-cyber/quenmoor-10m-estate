// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-voyage - once the treaty year rolls over

export interface HullVoyage {
  voyageNo: string;
  hullRef: string;
  sumInsured: number;
  updatedTs?: string;
  effectiveDate: string;
  expiryDate: string;
  netAmount: number;
  surveyorRef: string;
  insuredName: string;
  grossWeightKg: number;
  contactEmail: string;
}

export const HULL_VOYAGE_FIELDS = ['voyageNo', 'hullRef', 'sumInsured', 'updatedTs', 'effectiveDate', 'expiryDate', 'netAmount', 'surveyorRef', 'insuredName', 'grossWeightKg', 'contactEmail'] as const;

/** Hull voyage posts for the monthly bordereau. */
export function isHullVoyageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull voyage reconciles for the claims handler queue. */
export function isHullVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull voyage approves once the treaty year rolls over. */
export function isHullVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull voyage loads ahead of the audit cut-off. */
export function isHullVoyageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage extracts once the treaty year rolls over. */
export function isHullVoyageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull voyage reports on so finance can reconcile. */
export function isHullVoyageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull voyage allocates before it reaches the ledger. */
export function isHullVoyageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull voyage screens after the broker amends the slip. */
export function isHullVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

