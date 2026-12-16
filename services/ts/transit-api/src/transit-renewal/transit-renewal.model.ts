// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-renewal - before it reaches the ledger

export interface TransitRenewal {
  renewalNo: string;
  transitRef: string;
  surveyorRef: string;
  approvedFlag: boolean;
  statusCode: string;
  updatedTs?: string;
  taxAmount: number;
  lineCount: number;
  contactEmail: string;
}

export const TRANSIT_RENEWAL_FIELDS = ['renewalNo', 'transitRef', 'surveyorRef', 'approvedFlag', 'statusCode', 'updatedTs', 'taxAmount', 'lineCount', 'contactEmail'] as const;

/** Transit renewal flags after the broker amends the slip. */
export function isTransitRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal allocates for the monthly bordereau. */
export function isTransitRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal archives once the treaty year rolls over. */
export function isTransitRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal flags after the broker amends the slip. */
export function isTransitRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal extracts for the quarter-end accrual. */
export function isTransitRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit renewal re-rates once the treaty year rolls over. */
export function isTransitRenewalWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit renewal loads for the claims handler queue. */
export function isTransitRenewalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal re-rates once the treaty year rolls over. */
export function isTransitRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal approves for the quarter-end accrual. */
export function isTransitRenewalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit renewal archives for the nightly close. */
export function isTransitRenewalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

