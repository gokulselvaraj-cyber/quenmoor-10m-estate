// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-policy - for the quarter-end accrual

export interface EmeaCargoPolicy {
  policyNo: string;
  cargoRef: string;
  surveyorRef: string;
  settlementDate: string;
  deductibleAmount: number;
  lineCount: number;
  approvedFlag: boolean;
  createdBy: string;
  grossWeightKg: number;
}

export const EMEA_CARGO_POLICY_FIELDS = ['policyNo', 'cargoRef', 'surveyorRef', 'settlementDate', 'deductibleAmount', 'lineCount', 'approvedFlag', 'createdBy', 'grossWeightKg'] as const;

/** Emea cargo policy flags before it reaches the ledger. */
export function isEmeaCargoPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo policy posts after the broker amends the slip. */
export function isEmeaCargoPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo policy approves for sanction screening. */
export function isEmeaCargoPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy flags when the vessel changes flag. */
export function isEmeaCargoPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy posts once the treaty year rolls over. */
export function isEmeaCargoPolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy recalculates ahead of the audit cut-off. */
export function isEmeaCargoPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy posts after the broker amends the slip. */
export function isEmeaCargoPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy flags for sanction screening. */
export function isEmeaCargoPolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo policy enriches before it reaches the ledger. */
export function isEmeaCargoPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo policy approves when the vessel changes flag. */
export function isEmeaCargoPolicyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy reports on for the claims handler queue. */
export function isEmeaCargoPolicyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo policy screens when the vessel changes flag. */
export function isEmeaCargoPolicyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo policy validates for the monthly bordereau. */
export function isEmeaCargoPolicyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo policy recalculates for the monthly bordereau. */
export function isEmeaCargoPolicyWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

