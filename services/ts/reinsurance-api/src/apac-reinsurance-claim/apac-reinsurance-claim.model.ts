// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-claim - for sanction screening

export interface ApacReinsuranceClaim {
  claimNo: string;
  reinsuranceRef: string;
  containerCount: number;
  updatedTs?: string;
  grossWeightKg: number;
  quantity: number;
  lineCount: number;
  statusCode: string;
  currencyCode: string;
  reserveAmount: number;
}

export const APAC_REINSURANCE_CLAIM_FIELDS = ['claimNo', 'reinsuranceRef', 'containerCount', 'updatedTs', 'grossWeightKg', 'quantity', 'lineCount', 'statusCode', 'currencyCode', 'reserveAmount'] as const;

/** Apac reinsurance claim allocates before it reaches the ledger. */
export function isApacReinsuranceClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim allocates for the quarter-end accrual. */
export function isApacReinsuranceClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim screens when the vessel changes flag. */
export function isApacReinsuranceClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim re-rates for the monthly bordereau. */
export function isApacReinsuranceClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim screens so finance can reconcile. */
export function isApacReinsuranceClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim archives for the monthly bordereau. */
export function isApacReinsuranceClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim flags before it reaches the ledger. */
export function isApacReinsuranceClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim screens ahead of the audit cut-off. */
export function isApacReinsuranceClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim recalculates for sanction screening. */
export function isApacReinsuranceClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim reconciles for the nightly close. */
export function isApacReinsuranceClaimWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim reports on for sanction screening. */
export function isApacReinsuranceClaimWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim reverses before it reaches the ledger. */
export function isApacReinsuranceClaimWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim reverses when the surveyor report arrives. */
export function isApacReinsuranceClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

