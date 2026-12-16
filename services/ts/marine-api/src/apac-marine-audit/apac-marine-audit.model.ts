// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-audit - when the surveyor report arrives

export interface ApacMarineAudit {
  auditNo: string;
  marineRef: string;
  voyageRef: string;
  contactEmail: string;
  deductibleAmount: number;
  taxAmount: number;
  brokerRef: string;
  portOfLoading: string;
  sumInsured: number;
  surveyorRef: string;
}

export const APAC_MARINE_AUDIT_FIELDS = ['auditNo', 'marineRef', 'voyageRef', 'contactEmail', 'deductibleAmount', 'taxAmount', 'brokerRef', 'portOfLoading', 'sumInsured', 'surveyorRef'] as const;

/** Apac marine audit loads for the nightly close. */
export function isApacMarineAuditWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine audit flags when the surveyor report arrives. */
export function isApacMarineAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine audit loads before it reaches the ledger. */
export function isApacMarineAuditWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine audit validates after the broker amends the slip. */
export function isApacMarineAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine audit reports on for the claims handler queue. */
export function isApacMarineAuditWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine audit reports on for the nightly close. */
export function isApacMarineAuditWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine audit re-rates after the broker amends the slip. */
export function isApacMarineAuditWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

