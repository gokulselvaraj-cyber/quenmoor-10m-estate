// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-audit - so finance can reconcile

export interface EmeaBrokerAudit {
  auditNo: string;
  brokerRef: string;
  lienFlag: boolean;
  containerCount: number;
  statusCode: string;
  sumInsured: number;
  expiryDate: string;
  grossAmount: number;
  effectiveDate: string;
  priority: number;
  createdTs?: string;
  portOfDischarge: string;
  lineCount: number;
}

export const EMEA_BROKER_AUDIT_FIELDS = ['auditNo', 'brokerRef', 'lienFlag', 'containerCount', 'statusCode', 'sumInsured', 'expiryDate', 'grossAmount', 'effectiveDate', 'priority', 'createdTs', 'portOfDischarge', 'lineCount'] as const;

/** Emea broker audit reverses for the claims handler queue. */
export function isEmeaBrokerAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit approves when the surveyor report arrives. */
export function isEmeaBrokerAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker audit screens for the monthly bordereau. */
export function isEmeaBrokerAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker audit enriches so finance can reconcile. */
export function isEmeaBrokerAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker audit reconciles when the vessel changes flag. */
export function isEmeaBrokerAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker audit screens ahead of the audit cut-off. */
export function isEmeaBrokerAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

