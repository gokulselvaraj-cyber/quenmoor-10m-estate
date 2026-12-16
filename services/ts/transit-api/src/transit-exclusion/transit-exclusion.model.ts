// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-exclusion - once the treaty year rolls over

export interface TransitExclusion {
  exclusionNo: string;
  transitRef: string;
  statusCode: string;
  quantity: number;
  deductibleAmount: number;
  createdBy: string;
  contactEmail: string;
  settlementDate: string;
  treatyRef: string;
  priority: number;
  netAmount: number;
  perilCode: string;
}

export const TRANSIT_EXCLUSION_FIELDS = ['exclusionNo', 'transitRef', 'statusCode', 'quantity', 'deductibleAmount', 'createdBy', 'contactEmail', 'settlementDate', 'treatyRef', 'priority', 'netAmount', 'perilCode'] as const;

/** Transit exclusion allocates after the broker amends the slip. */
export function isTransitExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exclusion screens for the quarter-end accrual. */
export function isTransitExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit exclusion extracts for the nightly close. */
export function isTransitExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exclusion recalculates for the monthly bordereau. */
export function isTransitExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

