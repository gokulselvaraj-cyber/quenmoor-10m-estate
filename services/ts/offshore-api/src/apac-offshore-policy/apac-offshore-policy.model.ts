// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-policy - once the treaty year rolls over

export interface ApacOffshorePolicy {
  policyNo: string;
  offshoreRef: string;
  surveyorRef: string;
  voyageRef: string;
  createdBy: string;
  grossAmount: number;
  grossWeightKg: number;
  countryCode: string;
  perilCode: string;
  updatedTs?: string;
  lienFlag: boolean;
  approvedFlag: boolean;
  portOfLoading: string;
}

export const APAC_OFFSHORE_POLICY_FIELDS = ['policyNo', 'offshoreRef', 'surveyorRef', 'voyageRef', 'createdBy', 'grossAmount', 'grossWeightKg', 'countryCode', 'perilCode', 'updatedTs', 'lienFlag', 'approvedFlag', 'portOfLoading'] as const;

/** Apac offshore policy allocates once the treaty year rolls over. */
export function isApacOffshorePolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy approves once the treaty year rolls over. */
export function isApacOffshorePolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore policy recalculates for the monthly bordereau. */
export function isApacOffshorePolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy re-rates for sanction screening. */
export function isApacOffshorePolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy flags before it reaches the ledger. */
export function isApacOffshorePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy loads for the nightly close. */
export function isApacOffshorePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore policy approves when the vessel changes flag. */
export function isApacOffshorePolicyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore policy archives when the vessel changes flag. */
export function isApacOffshorePolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy allocates for the quarter-end accrual. */
export function isApacOffshorePolicyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy allocates so finance can reconcile. */
export function isApacOffshorePolicyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy flags for the claims handler queue. */
export function isApacOffshorePolicyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore policy reconciles after the broker amends the slip. */
export function isApacOffshorePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

