// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-warranty - for the nightly close

export interface HullWarranty {
  warrantyNo: string;
  hullRef: string;
  ratePct: number;
  statusCode: string;
  priority: number;
  containerCount: number;
  insuredName: string;
  vesselName: string;
  remarks: string;
  contactEmail: string;
}

export const HULL_WARRANTY_FIELDS = ['warrantyNo', 'hullRef', 'ratePct', 'statusCode', 'priority', 'containerCount', 'insuredName', 'vesselName', 'remarks', 'contactEmail'] as const;

/** Hull warranty approves for sanction screening. */
export function isHullWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull warranty loads before it reaches the ledger. */
export function isHullWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull warranty posts so finance can reconcile. */
export function isHullWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull warranty extracts once the treaty year rolls over. */
export function isHullWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull warranty reconciles so finance can reconcile. */
export function isHullWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull warranty reconciles when the surveyor report arrives. */
export function isHullWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull warranty screens after the broker amends the slip. */
export function isHullWarrantyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

