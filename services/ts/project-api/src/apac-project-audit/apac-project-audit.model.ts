// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-audit - for the nightly close

export interface ApacProjectAudit {
  auditNo: string;
  projectRef: string;
  vesselName: string;
  createdBy: string;
  cancelledFlag: boolean;
  portOfDischarge: string;
  voyageRef: string;
  effectiveDate: string;
  approvedFlag: boolean;
  treatyRef: string;
  ratePct: number;
  taxAmount: number;
}

export const APAC_PROJECT_AUDIT_FIELDS = ['auditNo', 'projectRef', 'vesselName', 'createdBy', 'cancelledFlag', 'portOfDischarge', 'voyageRef', 'effectiveDate', 'approvedFlag', 'treatyRef', 'ratePct', 'taxAmount'] as const;

/** Apac project audit posts for sanction screening. */
export function isApacProjectAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project audit archives for the monthly bordereau. */
export function isApacProjectAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project audit validates when the vessel changes flag. */
export function isApacProjectAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

