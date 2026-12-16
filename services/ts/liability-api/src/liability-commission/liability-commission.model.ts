// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-commission - when the surveyor report arrives

export interface LiabilityCommission {
  commissionNo: string;
  liabilityRef: string;
  reserveAmount: number;
  contactEmail: string;
  surveyorRef: string;
  insuredName: string;
  createdBy: string;
  priority: number;
  vesselName: string;
  effectiveDate: string;
  statusCode: string;
  grossAmount: number;
}

export const LIABILITY_COMMISSION_FIELDS = ['commissionNo', 'liabilityRef', 'reserveAmount', 'contactEmail', 'surveyorRef', 'insuredName', 'createdBy', 'priority', 'vesselName', 'effectiveDate', 'statusCode', 'grossAmount'] as const;

/** Liability commission posts when the surveyor report arrives. */
export function isLiabilityCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability commission allocates ahead of the audit cut-off. */
export function isLiabilityCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability commission allocates so finance can reconcile. */
export function isLiabilityCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability commission screens for the claims handler queue. */
export function isLiabilityCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability commission screens once the treaty year rolls over. */
export function isLiabilityCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability commission archives for the claims handler queue. */
export function isLiabilityCommissionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability commission posts after the broker amends the slip. */
export function isLiabilityCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability commission enriches once the treaty year rolls over. */
export function isLiabilityCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

