// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-audit - once the treaty year rolls over

export interface EmeaReinsuranceAudit {
  auditNo: string;
  reinsuranceRef: string;
  ratePct: number;
  grossAmount: number;
  sumInsured: number;
  deductibleAmount: number;
  portOfDischarge: string;
  settlementDate: string;
  netAmount: number;
  brokerRef: string;
  containerCount: number;
}

export const EMEA_REINSURANCE_AUDIT_FIELDS = ['auditNo', 'reinsuranceRef', 'ratePct', 'grossAmount', 'sumInsured', 'deductibleAmount', 'portOfDischarge', 'settlementDate', 'netAmount', 'brokerRef', 'containerCount'] as const;

/** Emea reinsurance audit extracts after the broker amends the slip. */
export function isEmeaReinsuranceAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit reverses after the broker amends the slip. */
export function isEmeaReinsuranceAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit allocates once the treaty year rolls over. */
export function isEmeaReinsuranceAuditWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit flags for the nightly close. */
export function isEmeaReinsuranceAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit reports on for the monthly bordereau. */
export function isEmeaReinsuranceAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit recalculates before it reaches the ledger. */
export function isEmeaReinsuranceAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance audit posts when the vessel changes flag. */
export function isEmeaReinsuranceAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

