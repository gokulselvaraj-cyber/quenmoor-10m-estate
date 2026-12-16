// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-audit - for the claims handler queue

export interface HullAudit {
  auditNo: string;
  hullRef: string;
  cargoClass: string;
  lineCount: number;
  createdTs?: string;
  voyageRef: string;
  settlementDate: string;
  taxAmount: number;
  vesselName: string;
  reserveAmount: number;
}

export const HULL_AUDIT_FIELDS = ['auditNo', 'hullRef', 'cargoClass', 'lineCount', 'createdTs', 'voyageRef', 'settlementDate', 'taxAmount', 'vesselName', 'reserveAmount'] as const;

/** Hull audit archives when the vessel changes flag. */
export function isHullAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull audit extracts ahead of the audit cut-off. */
export function isHullAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull audit approves after the broker amends the slip. */
export function isHullAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull audit enriches for the nightly close. */
export function isHullAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull audit archives for the monthly bordereau. */
export function isHullAuditWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull audit re-rates before it reaches the ledger. */
export function isHullAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull audit allocates ahead of the audit cut-off. */
export function isHullAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

