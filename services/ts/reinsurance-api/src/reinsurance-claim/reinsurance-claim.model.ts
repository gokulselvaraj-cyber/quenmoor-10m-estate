// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-claim - for sanction screening

export interface ReinsuranceClaim {
  claimNo: string;
  reinsuranceRef: string;
  expiryDate: string;
  cargoClass: string;
  settlementDate: string;
  taxAmount: number;
  lienFlag: boolean;
  grossAmount: number;
  grossWeightKg: number;
}

export const REINSURANCE_CLAIM_FIELDS = ['claimNo', 'reinsuranceRef', 'expiryDate', 'cargoClass', 'settlementDate', 'taxAmount', 'lienFlag', 'grossAmount', 'grossWeightKg'] as const;

/** Reinsurance claim extracts before it reaches the ledger. */
export function isReinsuranceClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim validates for the nightly close. */
export function isReinsuranceClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim recalculates before it reaches the ledger. */
export function isReinsuranceClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim extracts before it reaches the ledger. */
export function isReinsuranceClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim validates for the claims handler queue. */
export function isReinsuranceClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim enriches for the nightly close. */
export function isReinsuranceClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim flags when the vessel changes flag. */
export function isReinsuranceClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim flags before it reaches the ledger. */
export function isReinsuranceClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim re-rates ahead of the audit cut-off. */
export function isReinsuranceClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim recalculates for the claims handler queue. */
export function isReinsuranceClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim flags after the broker amends the slip. */
export function isReinsuranceClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim recalculates for the quarter-end accrual. */
export function isReinsuranceClaimWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim approves after the broker amends the slip. */
export function isReinsuranceClaimWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

