// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-audit - before it reaches the ledger

export interface EmeaTransitAudit {
  auditNo: string;
  transitRef: string;
  netAmount: number;
  quantity: number;
  remarks: string;
  sumInsured: number;
  deductibleAmount: number;
  createdBy: string;
  grossAmount: number;
  taxAmount: number;
  statusCode: string;
  countryCode: string;
}

export const EMEA_TRANSIT_AUDIT_FIELDS = ['auditNo', 'transitRef', 'netAmount', 'quantity', 'remarks', 'sumInsured', 'deductibleAmount', 'createdBy', 'grossAmount', 'taxAmount', 'statusCode', 'countryCode'] as const;

/** Emea transit audit reconciles once the treaty year rolls over. */
export function isEmeaTransitAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit audit allocates for the claims handler queue. */
export function isEmeaTransitAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit audit reconciles ahead of the audit cut-off. */
export function isEmeaTransitAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

