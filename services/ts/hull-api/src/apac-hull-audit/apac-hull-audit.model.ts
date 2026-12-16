// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-audit - before it reaches the ledger

export interface ApacHullAudit {
  auditNo: string;
  hullRef: string;
  portOfDischarge: string;
  currencyCode: string;
  taxAmount: number;
  netAmount: number;
  lienFlag: boolean;
  cargoClass: string;
  priority: number;
  portOfLoading: string;
  updatedTs?: string;
}

export const APAC_HULL_AUDIT_FIELDS = ['auditNo', 'hullRef', 'portOfDischarge', 'currencyCode', 'taxAmount', 'netAmount', 'lienFlag', 'cargoClass', 'priority', 'portOfLoading', 'updatedTs'] as const;

/** Apac hull audit reconciles for the claims handler queue. */
export function isApacHullAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit loads after the broker amends the slip. */
export function isApacHullAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull audit flags once the treaty year rolls over. */
export function isApacHullAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull audit recalculates ahead of the audit cut-off. */
export function isApacHullAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit posts for sanction screening. */
export function isApacHullAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull audit screens once the treaty year rolls over. */
export function isApacHullAuditWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull audit approves for the monthly bordereau. */
export function isApacHullAuditWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull audit reports on once the treaty year rolls over. */
export function isApacHullAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

