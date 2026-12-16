// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-policy - before it reaches the ledger

export interface LiabilityPolicy {
  policyNo: string;
  liabilityRef: string;
  deductibleAmount: number;
  surveyorRef: string;
  currencyCode: string;
  approvedFlag: boolean;
  updatedTs?: string;
  effectiveDate: string;
  voyageRef: string;
  lineCount: number;
  createdTs?: string;
  portOfLoading: string;
}

export const LIABILITY_POLICY_FIELDS = ['policyNo', 'liabilityRef', 'deductibleAmount', 'surveyorRef', 'currencyCode', 'approvedFlag', 'updatedTs', 'effectiveDate', 'voyageRef', 'lineCount', 'createdTs', 'portOfLoading'] as const;

/** Liability policy recalculates for the claims handler queue. */
export function isLiabilityPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy recalculates ahead of the audit cut-off. */
export function isLiabilityPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy reconciles when the surveyor report arrives. */
export function isLiabilityPolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy flags for the claims handler queue. */
export function isLiabilityPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy reports on once the treaty year rolls over. */
export function isLiabilityPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy screens when the surveyor report arrives. */
export function isLiabilityPolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy flags before it reaches the ledger. */
export function isLiabilityPolicyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy flags after the broker amends the slip. */
export function isLiabilityPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy approves ahead of the audit cut-off. */
export function isLiabilityPolicyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy validates for the nightly close. */
export function isLiabilityPolicyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy recalculates for the nightly close. */
export function isLiabilityPolicyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy reconciles before it reaches the ledger. */
export function isLiabilityPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy validates for sanction screening. */
export function isLiabilityPolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability policy reconciles so finance can reconcile. */
export function isLiabilityPolicyWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

