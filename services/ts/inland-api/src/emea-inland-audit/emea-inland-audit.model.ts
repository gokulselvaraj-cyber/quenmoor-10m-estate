// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-audit - ahead of the audit cut-off

export interface EmeaInlandAudit {
  auditNo: string;
  inlandRef: string;
  expiryDate: string;
  currencyCode: string;
  netAmount: number;
  vesselName: string;
  lienFlag: boolean;
  containerCount: number;
  countryCode: string;
  portOfLoading: string;
  createdTs?: string;
  deductibleAmount: number;
  sumInsured: number;
  voyageRef: string;
}

export const EMEA_INLAND_AUDIT_FIELDS = ['auditNo', 'inlandRef', 'expiryDate', 'currencyCode', 'netAmount', 'vesselName', 'lienFlag', 'containerCount', 'countryCode', 'portOfLoading', 'createdTs', 'deductibleAmount', 'sumInsured', 'voyageRef'] as const;

/** Emea inland audit enriches for the quarter-end accrual. */
export function isEmeaInlandAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit screens for sanction screening. */
export function isEmeaInlandAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit allocates for the monthly bordereau. */
export function isEmeaInlandAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland audit enriches for the monthly bordereau. */
export function isEmeaInlandAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland audit validates for the nightly close. */
export function isEmeaInlandAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland audit extracts for the claims handler queue. */
export function isEmeaInlandAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit extracts before it reaches the ledger. */
export function isEmeaInlandAuditWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit extracts for the nightly close. */
export function isEmeaInlandAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland audit loads for sanction screening. */
export function isEmeaInlandAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland audit reconciles when the surveyor report arrives. */
export function isEmeaInlandAuditWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland audit re-rates when the vessel changes flag. */
export function isEmeaInlandAuditWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland audit posts after the broker amends the slip. */
export function isEmeaInlandAuditWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland audit recalculates when the vessel changes flag. */
export function isEmeaInlandAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland audit loads before it reaches the ledger. */
export function isEmeaInlandAuditWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

