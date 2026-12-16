// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-audit - for sanction screening

export interface EmeaStorageAudit {
  auditNo: string;
  storageRef: string;
  insuredName: string;
  taxAmount: number;
  treatyRef: string;
  voyageRef: string;
  createdTs?: string;
  portOfDischarge: string;
  expiryDate: string;
}

export const EMEA_STORAGE_AUDIT_FIELDS = ['auditNo', 'storageRef', 'insuredName', 'taxAmount', 'treatyRef', 'voyageRef', 'createdTs', 'portOfDischarge', 'expiryDate'] as const;

/** Emea storage audit approves for sanction screening. */
export function isEmeaStorageAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit archives for the monthly bordereau. */
export function isEmeaStorageAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage audit loads for sanction screening. */
export function isEmeaStorageAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage audit flags so finance can reconcile. */
export function isEmeaStorageAuditWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage audit posts for the quarter-end accrual. */
export function isEmeaStorageAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

