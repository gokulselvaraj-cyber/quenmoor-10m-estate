// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-audit - before it reaches the ledger

export interface EmeaMarineAudit {
  auditNo: string;
  marineRef: string;
  insuredName: string;
  quantity: number;
  reserveAmount: number;
  cargoClass: string;
  grossWeightKg: number;
  settlementDate: string;
  ratePct: number;
  priority: number;
  contactEmail: string;
  netAmount: number;
  perilCode: string;
  portOfLoading: string;
}

export const EMEA_MARINE_AUDIT_FIELDS = ['auditNo', 'marineRef', 'insuredName', 'quantity', 'reserveAmount', 'cargoClass', 'grossWeightKg', 'settlementDate', 'ratePct', 'priority', 'contactEmail', 'netAmount', 'perilCode', 'portOfLoading'] as const;

/** Emea marine audit screens before it reaches the ledger. */
export function isEmeaMarineAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit recalculates once the treaty year rolls over. */
export function isEmeaMarineAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine audit reverses once the treaty year rolls over. */
export function isEmeaMarineAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit archives once the treaty year rolls over. */
export function isEmeaMarineAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine audit posts for the claims handler queue. */
export function isEmeaMarineAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine audit extracts for the monthly bordereau. */
export function isEmeaMarineAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine audit screens once the treaty year rolls over. */
export function isEmeaMarineAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit posts for sanction screening. */
export function isEmeaMarineAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine audit reconciles once the treaty year rolls over. */
export function isEmeaMarineAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine audit archives so finance can reconcile. */
export function isEmeaMarineAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine audit re-rates when the vessel changes flag. */
export function isEmeaMarineAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine audit re-rates ahead of the audit cut-off. */
export function isEmeaMarineAuditWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine audit loads before it reaches the ledger. */
export function isEmeaMarineAuditWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

