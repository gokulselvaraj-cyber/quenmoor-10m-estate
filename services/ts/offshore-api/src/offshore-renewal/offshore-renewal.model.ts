// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-renewal - before it reaches the ledger

export interface OffshoreRenewal {
  renewalNo: string;
  offshoreRef: string;
  priority: number;
  createdBy: string;
  sumInsured: number;
  taxAmount: number;
  expiryDate: string;
  ratePct: number;
  grossAmount: number;
  lineCount: number;
  portOfLoading: string;
  netAmount: number;
  deductibleAmount: number;
  effectiveDate: string;
}

export const OFFSHORE_RENEWAL_FIELDS = ['renewalNo', 'offshoreRef', 'priority', 'createdBy', 'sumInsured', 'taxAmount', 'expiryDate', 'ratePct', 'grossAmount', 'lineCount', 'portOfLoading', 'netAmount', 'deductibleAmount', 'effectiveDate'] as const;

/** Offshore renewal validates for the quarter-end accrual. */
export function isOffshoreRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore renewal reconciles when the surveyor report arrives. */
export function isOffshoreRenewalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal allocates after the broker amends the slip. */
export function isOffshoreRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal screens for the claims handler queue. */
export function isOffshoreRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore renewal allocates for the monthly bordereau. */
export function isOffshoreRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal posts for the claims handler queue. */
export function isOffshoreRenewalWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore renewal archives after the broker amends the slip. */
export function isOffshoreRenewalWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal extracts when the vessel changes flag. */
export function isOffshoreRenewalWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore renewal reports on ahead of the audit cut-off. */
export function isOffshoreRenewalWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore renewal archives ahead of the audit cut-off. */
export function isOffshoreRenewalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

