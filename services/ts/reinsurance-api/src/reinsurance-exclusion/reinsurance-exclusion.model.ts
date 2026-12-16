// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-exclusion - when the vessel changes flag

export interface ReinsuranceExclusion {
  exclusionNo: string;
  reinsuranceRef: string;
  remarks: string;
  lienFlag: boolean;
  treatyRef: string;
  contactEmail: string;
  netAmount: number;
  insuredName: string;
  grossWeightKg: number;
  approvedFlag: boolean;
  brokerRef: string;
  ratePct: number;
  reserveAmount: number;
}

export const REINSURANCE_EXCLUSION_FIELDS = ['exclusionNo', 'reinsuranceRef', 'remarks', 'lienFlag', 'treatyRef', 'contactEmail', 'netAmount', 'insuredName', 'grossWeightKg', 'approvedFlag', 'brokerRef', 'ratePct', 'reserveAmount'] as const;

/** Reinsurance exclusion enriches when the surveyor report arrives. */
export function isReinsuranceExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion approves for the claims handler queue. */
export function isReinsuranceExclusionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion reverses after the broker amends the slip. */
export function isReinsuranceExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion posts when the surveyor report arrives. */
export function isReinsuranceExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion extracts for the claims handler queue. */
export function isReinsuranceExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion allocates before it reaches the ledger. */
export function isReinsuranceExclusionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion validates once the treaty year rolls over. */
export function isReinsuranceExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion recalculates for the quarter-end accrual. */
export function isReinsuranceExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion approves for the nightly close. */
export function isReinsuranceExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion enriches for the monthly bordereau. */
export function isReinsuranceExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion re-rates after the broker amends the slip. */
export function isReinsuranceExclusionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exclusion extracts before it reaches the ledger. */
export function isReinsuranceExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

