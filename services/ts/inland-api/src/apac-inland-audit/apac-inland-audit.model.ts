// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-audit - when the surveyor report arrives

export interface ApacInlandAudit {
  auditNo: string;
  inlandRef: string;
  quantity: number;
  perilCode: string;
  vesselName: string;
  countryCode: string;
  voyageRef: string;
  cancelledFlag: boolean;
  effectiveDate: string;
  expiryDate: string;
  netAmount: number;
}

export const APAC_INLAND_AUDIT_FIELDS = ['auditNo', 'inlandRef', 'quantity', 'perilCode', 'vesselName', 'countryCode', 'voyageRef', 'cancelledFlag', 'effectiveDate', 'expiryDate', 'netAmount'] as const;

/** Apac inland audit enriches when the vessel changes flag. */
export function isApacInlandAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit validates when the surveyor report arrives. */
export function isApacInlandAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland audit allocates so finance can reconcile. */
export function isApacInlandAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit approves when the surveyor report arrives. */
export function isApacInlandAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland audit enriches ahead of the audit cut-off. */
export function isApacInlandAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland audit screens when the vessel changes flag. */
export function isApacInlandAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland audit loads so finance can reconcile. */
export function isApacInlandAuditWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland audit flags for the claims handler queue. */
export function isApacInlandAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland audit reconciles for the quarter-end accrual. */
export function isApacInlandAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland audit re-rates when the vessel changes flag. */
export function isApacInlandAuditWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland audit reports on when the surveyor report arrives. */
export function isApacInlandAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

