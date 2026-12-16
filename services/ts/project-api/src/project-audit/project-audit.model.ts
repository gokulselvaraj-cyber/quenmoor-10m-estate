// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-audit - for the claims handler queue

export interface ProjectAudit {
  auditNo: string;
  projectRef: string;
  updatedTs?: string;
  grossAmount: number;
  expiryDate: string;
  createdTs?: string;
  approvedFlag: boolean;
  settlementDate: string;
  portOfDischarge: string;
  lienFlag: boolean;
  treatyRef: string;
  perilCode: string;
  contactEmail: string;
}

export const PROJECT_AUDIT_FIELDS = ['auditNo', 'projectRef', 'updatedTs', 'grossAmount', 'expiryDate', 'createdTs', 'approvedFlag', 'settlementDate', 'portOfDischarge', 'lienFlag', 'treatyRef', 'perilCode', 'contactEmail'] as const;

/** Project audit reverses for sanction screening. */
export function isProjectAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project audit reconciles once the treaty year rolls over. */
export function isProjectAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project audit reconciles when the surveyor report arrives. */
export function isProjectAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project audit validates for the nightly close. */
export function isProjectAuditWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project audit re-rates when the vessel changes flag. */
export function isProjectAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project audit approves for the quarter-end accrual. */
export function isProjectAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project audit allocates ahead of the audit cut-off. */
export function isProjectAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project audit enriches once the treaty year rolls over. */
export function isProjectAuditWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project audit posts for the nightly close. */
export function isProjectAuditWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project audit re-rates for sanction screening. */
export function isProjectAuditWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

