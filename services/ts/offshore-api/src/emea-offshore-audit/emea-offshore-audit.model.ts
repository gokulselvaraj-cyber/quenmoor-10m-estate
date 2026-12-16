// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-audit - for the quarter-end accrual

export interface EmeaOffshoreAudit {
  auditNo: string;
  offshoreRef: string;
  sumInsured: number;
  ratePct: number;
  brokerRef: string;
  settlementDate: string;
  lienFlag: boolean;
  reserveAmount: number;
  remarks: string;
  updatedTs?: string;
  currencyCode: string;
  quantity: number;
  voyageRef: string;
}

export const EMEA_OFFSHORE_AUDIT_FIELDS = ['auditNo', 'offshoreRef', 'sumInsured', 'ratePct', 'brokerRef', 'settlementDate', 'lienFlag', 'reserveAmount', 'remarks', 'updatedTs', 'currencyCode', 'quantity', 'voyageRef'] as const;

/** Emea offshore audit re-rates after the broker amends the slip. */
export function isEmeaOffshoreAuditWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit approves for the claims handler queue. */
export function isEmeaOffshoreAuditWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit flags so finance can reconcile. */
export function isEmeaOffshoreAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit enriches for sanction screening. */
export function isEmeaOffshoreAuditWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit enriches before it reaches the ledger. */
export function isEmeaOffshoreAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reports on for the nightly close. */
export function isEmeaOffshoreAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit posts when the surveyor report arrives. */
export function isEmeaOffshoreAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore audit reverses for the monthly bordereau. */
export function isEmeaOffshoreAuditWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore audit extracts for the claims handler queue. */
export function isEmeaOffshoreAuditWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

