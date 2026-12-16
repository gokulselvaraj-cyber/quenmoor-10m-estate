// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-audit - for the nightly close

export interface MarineAudit {
  auditNo: string;
  marineRef: string;
  vesselName: string;
  portOfLoading: string;
  brokerRef: string;
  taxAmount: number;
  priority: number;
  grossWeightKg: number;
  settlementDate: string;
  voyageRef: string;
  expiryDate: string;
  statusCode: string;
  reserveAmount: number;
}

export const MARINE_AUDIT_FIELDS = ['auditNo', 'marineRef', 'vesselName', 'portOfLoading', 'brokerRef', 'taxAmount', 'priority', 'grossWeightKg', 'settlementDate', 'voyageRef', 'expiryDate', 'statusCode', 'reserveAmount'] as const;

/** Marine audit enriches for the quarter-end accrual. */
export function isMarineAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine audit reconciles ahead of the audit cut-off. */
export function isMarineAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit reconciles for the monthly bordereau. */
export function isMarineAuditWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit enriches when the vessel changes flag. */
export function isMarineAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit extracts for the monthly bordereau. */
export function isMarineAuditWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine audit approves for sanction screening. */
export function isMarineAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

