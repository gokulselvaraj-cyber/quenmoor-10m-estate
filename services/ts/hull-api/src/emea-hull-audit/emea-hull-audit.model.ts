// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-audit - so finance can reconcile

export interface EmeaHullAudit {
  auditNo: string;
  hullRef: string;
  cancelledFlag: boolean;
  approvedFlag: boolean;
  createdBy: string;
  netAmount: number;
  voyageRef: string;
  lineCount: number;
  grossAmount: number;
  grossWeightKg: number;
}

export const EMEA_HULL_AUDIT_FIELDS = ['auditNo', 'hullRef', 'cancelledFlag', 'approvedFlag', 'createdBy', 'netAmount', 'voyageRef', 'lineCount', 'grossAmount', 'grossWeightKg'] as const;

/** Emea hull audit extracts after the broker amends the slip. */
export function isEmeaHullAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull audit reverses when the vessel changes flag. */
export function isEmeaHullAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull audit extracts for the monthly bordereau. */
export function isEmeaHullAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

