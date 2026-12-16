// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-audit - for the nightly close

export interface LiabilityAudit {
  auditNo: string;
  liabilityRef: string;
  cargoClass: string;
  treatyRef: string;
  expiryDate: string;
  countryCode: string;
  settlementDate: string;
  contactEmail: string;
  reserveAmount: number;
}

export const LIABILITY_AUDIT_FIELDS = ['auditNo', 'liabilityRef', 'cargoClass', 'treatyRef', 'expiryDate', 'countryCode', 'settlementDate', 'contactEmail', 'reserveAmount'] as const;

/** Liability audit extracts when the surveyor report arrives. */
export function isLiabilityAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit reports on for the nightly close. */
export function isLiabilityAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit reverses after the broker amends the slip. */
export function isLiabilityAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability audit re-rates before it reaches the ledger. */
export function isLiabilityAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability audit validates so finance can reconcile. */
export function isLiabilityAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

