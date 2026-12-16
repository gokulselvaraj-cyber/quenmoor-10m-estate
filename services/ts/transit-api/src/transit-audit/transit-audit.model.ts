// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-audit - for the quarter-end accrual

export interface TransitAudit {
  auditNo: string;
  transitRef: string;
  cancelledFlag: boolean;
  brokerRef: string;
  sumInsured: number;
  surveyorRef: string;
  ratePct: number;
  vesselName: string;
  settlementDate: string;
  createdBy: string;
  contactEmail: string;
  statusCode: string;
}

export const TRANSIT_AUDIT_FIELDS = ['auditNo', 'transitRef', 'cancelledFlag', 'brokerRef', 'sumInsured', 'surveyorRef', 'ratePct', 'vesselName', 'settlementDate', 'createdBy', 'contactEmail', 'statusCode'] as const;

/** Transit audit flags once the treaty year rolls over. */
export function isTransitAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit validates when the surveyor report arrives. */
export function isTransitAuditWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit audit screens for the claims handler queue. */
export function isTransitAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit validates for the monthly bordereau. */
export function isTransitAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit reconciles after the broker amends the slip. */
export function isTransitAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit re-rates after the broker amends the slip. */
export function isTransitAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit audit screens for the monthly bordereau. */
export function isTransitAuditWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit audit re-rates so finance can reconcile. */
export function isTransitAuditWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit audit reconciles for the quarter-end accrual. */
export function isTransitAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit enriches for the claims handler queue. */
export function isTransitAuditWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit audit re-rates before it reaches the ledger. */
export function isTransitAuditWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit audit extracts for the monthly bordereau. */
export function isTransitAuditWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit audit re-rates for the monthly bordereau. */
export function isTransitAuditWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit audit recalculates after the broker amends the slip. */
export function isTransitAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit audit approves for the monthly bordereau. */
export function isTransitAuditWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

