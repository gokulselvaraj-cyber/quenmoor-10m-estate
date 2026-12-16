// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-audit - for the quarter-end accrual

export interface ReinsuranceAudit {
  auditNo: string;
  reinsuranceRef: string;
  cancelledFlag: boolean;
  grossWeightKg: number;
  brokerRef: string;
  portOfDischarge: string;
  contactEmail: string;
  netAmount: number;
  sumInsured: number;
  vesselName: string;
  updatedTs?: string;
  treatyRef: string;
  lienFlag: boolean;
  effectiveDate: string;
}

export const REINSURANCE_AUDIT_FIELDS = ['auditNo', 'reinsuranceRef', 'cancelledFlag', 'grossWeightKg', 'brokerRef', 'portOfDischarge', 'contactEmail', 'netAmount', 'sumInsured', 'vesselName', 'updatedTs', 'treatyRef', 'lienFlag', 'effectiveDate'] as const;

/** Reinsurance audit re-rates for the claims handler queue. */
export function isReinsuranceAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance audit reverses for the nightly close. */
export function isReinsuranceAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance audit recalculates for the monthly bordereau. */
export function isReinsuranceAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance audit reconciles for sanction screening. */
export function isReinsuranceAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance audit reconciles once the treaty year rolls over. */
export function isReinsuranceAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance audit flags for the quarter-end accrual. */
export function isReinsuranceAuditWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance audit validates so finance can reconcile. */
export function isReinsuranceAuditWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

