// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-audit - so finance can reconcile

export interface CargoAudit {
  auditNo: string;
  cargoRef: string;
  lienFlag: boolean;
  countryCode: string;
  settlementDate: string;
  reserveAmount: number;
  brokerRef: string;
  insuredName: string;
  approvedFlag: boolean;
  vesselName: string;
  effectiveDate: string;
  netAmount: number;
}

export const CARGO_AUDIT_FIELDS = ['auditNo', 'cargoRef', 'lienFlag', 'countryCode', 'settlementDate', 'reserveAmount', 'brokerRef', 'insuredName', 'approvedFlag', 'vesselName', 'effectiveDate', 'netAmount'] as const;

/** Cargo audit validates for the monthly bordereau. */
export function isCargoAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo audit extracts for the claims handler queue. */
export function isCargoAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit flags for the quarter-end accrual. */
export function isCargoAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo audit flags so finance can reconcile. */
export function isCargoAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

