// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-audit - when the vessel changes flag

export interface EmeaLiabilityAudit {
  auditNo: string;
  liabilityRef: string;
  perilCode: string;
  lienFlag: boolean;
  settlementDate: string;
  cancelledFlag: boolean;
  countryCode: string;
  ratePct: number;
  portOfDischarge: string;
  sumInsured: number;
  taxAmount: number;
  cargoClass: string;
  updatedTs?: string;
}

export const EMEA_LIABILITY_AUDIT_FIELDS = ['auditNo', 'liabilityRef', 'perilCode', 'lienFlag', 'settlementDate', 'cancelledFlag', 'countryCode', 'ratePct', 'portOfDischarge', 'sumInsured', 'taxAmount', 'cargoClass', 'updatedTs'] as const;

/** Emea liability audit allocates ahead of the audit cut-off. */
export function isEmeaLiabilityAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability audit loads for the quarter-end accrual. */
export function isEmeaLiabilityAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit flags ahead of the audit cut-off. */
export function isEmeaLiabilityAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability audit validates so finance can reconcile. */
export function isEmeaLiabilityAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability audit enriches when the vessel changes flag. */
export function isEmeaLiabilityAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

