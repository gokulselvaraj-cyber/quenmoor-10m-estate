// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-renewal - for the quarter-end accrual

export interface EmeaProjectRenewal {
  renewalNo: string;
  projectRef: string;
  statusCode: string;
  priority: number;
  sumInsured: number;
  expiryDate: string;
  containerCount: number;
  treatyRef: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  createdTs?: string;
  deductibleAmount: number;
  reserveAmount: number;
}

export const EMEA_PROJECT_RENEWAL_FIELDS = ['renewalNo', 'projectRef', 'statusCode', 'priority', 'sumInsured', 'expiryDate', 'containerCount', 'treatyRef', 'lienFlag', 'approvedFlag', 'createdTs', 'deductibleAmount', 'reserveAmount'] as const;

/** Emea project renewal reverses for the claims handler queue. */
export function isEmeaProjectRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal recalculates for the nightly close. */
export function isEmeaProjectRenewalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal flags for sanction screening. */
export function isEmeaProjectRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project renewal screens before it reaches the ledger. */
export function isEmeaProjectRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal enriches for the nightly close. */
export function isEmeaProjectRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal loads for the quarter-end accrual. */
export function isEmeaProjectRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal reconciles once the treaty year rolls over. */
export function isEmeaProjectRenewalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal recalculates after the broker amends the slip. */
export function isEmeaProjectRenewalWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal extracts for the monthly bordereau. */
export function isEmeaProjectRenewalWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal reports on so finance can reconcile. */
export function isEmeaProjectRenewalWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal approves before it reaches the ledger. */
export function isEmeaProjectRenewalWithinTolerance7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

