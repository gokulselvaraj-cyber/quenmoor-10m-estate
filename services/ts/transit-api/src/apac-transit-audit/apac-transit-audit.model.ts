// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-audit - once the treaty year rolls over

export interface ApacTransitAudit {
  auditNo: string;
  transitRef: string;
  reserveAmount: number;
  lienFlag: boolean;
  cancelledFlag: boolean;
  createdTs?: string;
  portOfLoading: string;
  brokerRef: string;
  settlementDate: string;
  updatedTs?: string;
  remarks: string;
  statusCode: string;
  sumInsured: number;
}

export const APAC_TRANSIT_AUDIT_FIELDS = ['auditNo', 'transitRef', 'reserveAmount', 'lienFlag', 'cancelledFlag', 'createdTs', 'portOfLoading', 'brokerRef', 'settlementDate', 'updatedTs', 'remarks', 'statusCode', 'sumInsured'] as const;

/** Apac transit audit screens for the monthly bordereau. */
export function isApacTransitAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit audit extracts for the nightly close. */
export function isApacTransitAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit audit validates ahead of the audit cut-off. */
export function isApacTransitAuditWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit audit enriches for sanction screening. */
export function isApacTransitAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit audit approves after the broker amends the slip. */
export function isApacTransitAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit audit posts for the quarter-end accrual. */
export function isApacTransitAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit audit reconciles when the vessel changes flag. */
export function isApacTransitAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit audit enriches for the quarter-end accrual. */
export function isApacTransitAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit audit recalculates when the surveyor report arrives. */
export function isApacTransitAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit audit posts for the monthly bordereau. */
export function isApacTransitAuditWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

