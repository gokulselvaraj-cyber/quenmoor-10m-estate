// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-audit - for the quarter-end accrual

export interface EmeaCargoAudit {
  auditNo: string;
  cargoRef: string;
  priority: number;
  updatedTs?: string;
  surveyorRef: string;
  lienFlag: boolean;
  sumInsured: number;
  approvedFlag: boolean;
  quantity: number;
}

export const EMEA_CARGO_AUDIT_FIELDS = ['auditNo', 'cargoRef', 'priority', 'updatedTs', 'surveyorRef', 'lienFlag', 'sumInsured', 'approvedFlag', 'quantity'] as const;

/** Emea cargo audit allocates for sanction screening. */
export function isEmeaCargoAuditWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo audit screens when the surveyor report arrives. */
export function isEmeaCargoAuditWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit enriches after the broker amends the slip. */
export function isEmeaCargoAuditWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo audit posts for the claims handler queue. */
export function isEmeaCargoAuditWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo audit validates before it reaches the ledger. */
export function isEmeaCargoAuditWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit reverses for the quarter-end accrual. */
export function isEmeaCargoAuditWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit posts when the vessel changes flag. */
export function isEmeaCargoAuditWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit recalculates ahead of the audit cut-off. */
export function isEmeaCargoAuditWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo audit posts for the quarter-end accrual. */
export function isEmeaCargoAuditWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo audit posts once the treaty year rolls over. */
export function isEmeaCargoAuditWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo audit archives after the broker amends the slip. */
export function isEmeaCargoAuditWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

