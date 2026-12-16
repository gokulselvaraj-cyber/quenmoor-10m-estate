// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-audit - when the vessel changes flag

export interface ApacReinsuranceAudit {
  auditNo: string;
  reinsuranceRef: string;
  expiryDate: string;
  vesselName: string;
  lineCount: number;
  portOfDischarge: string;
  approvedFlag: boolean;
  surveyorRef: string;
  containerCount: number;
  lienFlag: boolean;
  cargoClass: string;
}

export const APAC_REINSURANCE_AUDIT_FIELDS = ['auditNo', 'reinsuranceRef', 'expiryDate', 'vesselName', 'lineCount', 'portOfDischarge', 'approvedFlag', 'surveyorRef', 'containerCount', 'lienFlag', 'cargoClass'] as const;

/** Apac reinsurance audit reverses for the monthly bordereau. */
export function isApacReinsuranceAuditWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit recalculates when the surveyor report arrives. */
export function isApacReinsuranceAuditWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit extracts when the vessel changes flag. */
export function isApacReinsuranceAuditWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit extracts after the broker amends the slip. */
export function isApacReinsuranceAuditWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit screens once the treaty year rolls over. */
export function isApacReinsuranceAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit posts for the quarter-end accrual. */
export function isApacReinsuranceAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit reverses when the vessel changes flag. */
export function isApacReinsuranceAuditWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit re-rates before it reaches the ledger. */
export function isApacReinsuranceAuditWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit reports on so finance can reconcile. */
export function isApacReinsuranceAuditWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit loads for the quarter-end accrual. */
export function isApacReinsuranceAuditWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit reverses after the broker amends the slip. */
export function isApacReinsuranceAuditWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit reports on once the treaty year rolls over. */
export function isApacReinsuranceAuditWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance audit reverses before it reaches the ledger. */
export function isApacReinsuranceAuditWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

