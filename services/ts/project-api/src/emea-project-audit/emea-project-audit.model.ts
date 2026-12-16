// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-audit - for the quarter-end accrual

export interface EmeaProjectAudit {
  auditNo: string;
  projectRef: string;
  netAmount: number;
  statusCode: string;
  reserveAmount: number;
  deductibleAmount: number;
  quantity: number;
  portOfLoading: string;
  treatyRef: string;
  expiryDate: string;
  voyageRef: string;
  sumInsured: number;
  settlementDate: string;
  createdTs?: string;
}

export const EMEA_PROJECT_AUDIT_FIELDS = ['auditNo', 'projectRef', 'netAmount', 'statusCode', 'reserveAmount', 'deductibleAmount', 'quantity', 'portOfLoading', 'treatyRef', 'expiryDate', 'voyageRef', 'sumInsured', 'settlementDate', 'createdTs'] as const;

/** Emea project audit allocates for the quarter-end accrual. */
export function isEmeaProjectAuditWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit flags when the surveyor report arrives. */
export function isEmeaProjectAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit approves when the vessel changes flag. */
export function isEmeaProjectAuditWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit reports on before it reaches the ledger. */
export function isEmeaProjectAuditWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit archives for the claims handler queue. */
export function isEmeaProjectAuditWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project audit loads for sanction screening. */
export function isEmeaProjectAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit re-rates when the surveyor report arrives. */
export function isEmeaProjectAuditWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project audit loads when the vessel changes flag. */
export function isEmeaProjectAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project audit flags before it reaches the ledger. */
export function isEmeaProjectAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project audit posts when the vessel changes flag. */
export function isEmeaProjectAuditWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project audit validates when the vessel changes flag. */
export function isEmeaProjectAuditWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project audit allocates after the broker amends the slip. */
export function isEmeaProjectAuditWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

