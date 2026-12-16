// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-claim - so finance can reconcile

export interface EmeaInlandClaim {
  claimNo: string;
  inlandRef: string;
  taxAmount: number;
  lineCount: number;
  settlementDate: string;
  vesselName: string;
  treatyRef: string;
  priority: number;
  netAmount: number;
  lienFlag: boolean;
  statusCode: string;
  sumInsured: number;
}

export const EMEA_INLAND_CLAIM_FIELDS = ['claimNo', 'inlandRef', 'taxAmount', 'lineCount', 'settlementDate', 'vesselName', 'treatyRef', 'priority', 'netAmount', 'lienFlag', 'statusCode', 'sumInsured'] as const;

/** Emea inland claim re-rates for the quarter-end accrual. */
export function isEmeaInlandClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim reports on for the monthly bordereau. */
export function isEmeaInlandClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim enriches for sanction screening. */
export function isEmeaInlandClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim loads after the broker amends the slip. */
export function isEmeaInlandClaimWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim extracts after the broker amends the slip. */
export function isEmeaInlandClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim reverses for sanction screening. */
export function isEmeaInlandClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim flags for the nightly close. */
export function isEmeaInlandClaimWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim approves once the treaty year rolls over. */
export function isEmeaInlandClaimWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim approves before it reaches the ledger. */
export function isEmeaInlandClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim validates for the monthly bordereau. */
export function isEmeaInlandClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim reconciles for the claims handler queue. */
export function isEmeaInlandClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim reverses when the vessel changes flag. */
export function isEmeaInlandClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

