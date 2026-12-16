// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-policy - before it reaches the ledger

export interface ReinsurancePolicy {
  policyNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  approvedFlag: boolean;
  surveyorRef: string;
  treatyRef: string;
  grossWeightKg: number;
  lienFlag: boolean;
  quantity: number;
  reserveAmount: number;
  createdBy: string;
  effectiveDate: string;
}

export const REINSURANCE_POLICY_FIELDS = ['policyNo', 'reinsuranceRef', 'settlementDate', 'approvedFlag', 'surveyorRef', 'treatyRef', 'grossWeightKg', 'lienFlag', 'quantity', 'reserveAmount', 'createdBy', 'effectiveDate'] as const;

/** Reinsurance policy archives after the broker amends the slip. */
export function isReinsurancePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy posts for sanction screening. */
export function isReinsurancePolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy enriches after the broker amends the slip. */
export function isReinsurancePolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance policy re-rates for the nightly close. */
export function isReinsurancePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy loads ahead of the audit cut-off. */
export function isReinsurancePolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy loads once the treaty year rolls over. */
export function isReinsurancePolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance policy loads for the quarter-end accrual. */
export function isReinsurancePolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance policy posts so finance can reconcile. */
export function isReinsurancePolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy screens for the quarter-end accrual. */
export function isReinsurancePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

