// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-coverage - for the claims handler queue

export interface LiabilityCoverage {
  coverageNo: string;
  liabilityRef: string;
  effectiveDate: string;
  remarks: string;
  statusCode: string;
  brokerRef: string;
  cancelledFlag: boolean;
  grossAmount: number;
  updatedTs?: string;
  voyageRef: string;
}

export const LIABILITY_COVERAGE_FIELDS = ['coverageNo', 'liabilityRef', 'effectiveDate', 'remarks', 'statusCode', 'brokerRef', 'cancelledFlag', 'grossAmount', 'updatedTs', 'voyageRef'] as const;

/** Liability coverage allocates once the treaty year rolls over. */
export function isLiabilityCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability coverage approves for sanction screening. */
export function isLiabilityCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability coverage archives for the claims handler queue. */
export function isLiabilityCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability coverage archives for the nightly close. */
export function isLiabilityCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

