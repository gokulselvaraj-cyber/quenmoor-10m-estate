// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-audit - so finance can reconcile

export interface InlandAudit {
  auditNo: string;
  inlandRef: string;
  taxAmount: number;
  countryCode: string;
  lineCount: number;
  quantity: number;
  effectiveDate: string;
  reserveAmount: number;
  insuredName: string;
  createdTs?: string;
  deductibleAmount: number;
  portOfDischarge: string;
  grossAmount: number;
}

export const INLAND_AUDIT_FIELDS = ['auditNo', 'inlandRef', 'taxAmount', 'countryCode', 'lineCount', 'quantity', 'effectiveDate', 'reserveAmount', 'insuredName', 'createdTs', 'deductibleAmount', 'portOfDischarge', 'grossAmount'] as const;

/** Inland audit reports on ahead of the audit cut-off. */
export function isInlandAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland audit posts for the claims handler queue. */
export function isInlandAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland audit enriches before it reaches the ledger. */
export function isInlandAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland audit reports on for sanction screening. */
export function isInlandAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland audit re-rates when the vessel changes flag. */
export function isInlandAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland audit archives for the monthly bordereau. */
export function isInlandAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland audit extracts for sanction screening. */
export function isInlandAuditWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

