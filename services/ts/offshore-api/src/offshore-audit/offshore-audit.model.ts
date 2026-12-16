// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-audit - when the vessel changes flag

export interface OffshoreAudit {
  auditNo: string;
  offshoreRef: string;
  portOfLoading: string;
  voyageRef: string;
  priority: number;
  quantity: number;
  perilCode: string;
  portOfDischarge: string;
  contactEmail: string;
  currencyCode: string;
  deductibleAmount: number;
}

export const OFFSHORE_AUDIT_FIELDS = ['auditNo', 'offshoreRef', 'portOfLoading', 'voyageRef', 'priority', 'quantity', 'perilCode', 'portOfDischarge', 'contactEmail', 'currencyCode', 'deductibleAmount'] as const;

/** Offshore audit screens once the treaty year rolls over. */
export function isOffshoreAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore audit approves so finance can reconcile. */
export function isOffshoreAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore audit allocates once the treaty year rolls over. */
export function isOffshoreAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore audit reconciles for the nightly close. */
export function isOffshoreAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore audit archives when the vessel changes flag. */
export function isOffshoreAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore audit posts ahead of the audit cut-off. */
export function isOffshoreAuditWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore audit enriches once the treaty year rolls over. */
export function isOffshoreAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore audit validates for the claims handler queue. */
export function isOffshoreAuditWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore audit extracts for sanction screening. */
export function isOffshoreAuditWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore audit reports on after the broker amends the slip. */
export function isOffshoreAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore audit loads for sanction screening. */
export function isOffshoreAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

