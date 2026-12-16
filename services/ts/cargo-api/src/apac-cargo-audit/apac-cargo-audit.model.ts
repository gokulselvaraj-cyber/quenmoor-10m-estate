// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-audit - before it reaches the ledger

export interface ApacCargoAudit {
  auditNo: string;
  cargoRef: string;
  brokerRef: string;
  netAmount: number;
  reserveAmount: number;
  quantity: number;
  lienFlag: boolean;
  treatyRef: string;
  effectiveDate: string;
  containerCount: number;
  sumInsured: number;
  cancelledFlag: boolean;
  deductibleAmount: number;
}

export const APAC_CARGO_AUDIT_FIELDS = ['auditNo', 'cargoRef', 'brokerRef', 'netAmount', 'reserveAmount', 'quantity', 'lienFlag', 'treatyRef', 'effectiveDate', 'containerCount', 'sumInsured', 'cancelledFlag', 'deductibleAmount'] as const;

/** Apac cargo audit loads so finance can reconcile. */
export function isApacCargoAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo audit posts for sanction screening. */
export function isApacCargoAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit loads once the treaty year rolls over. */
export function isApacCargoAuditWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo audit archives when the vessel changes flag. */
export function isApacCargoAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit reverses once the treaty year rolls over. */
export function isApacCargoAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit re-rates for sanction screening. */
export function isApacCargoAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo audit re-rates for the monthly bordereau. */
export function isApacCargoAuditWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo audit reconciles once the treaty year rolls over. */
export function isApacCargoAuditWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

