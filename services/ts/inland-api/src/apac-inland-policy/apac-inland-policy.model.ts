// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-policy - for the nightly close

export interface ApacInlandPolicy {
  policyNo: string;
  inlandRef: string;
  containerCount: number;
  vesselName: string;
  quantity: number;
  taxAmount: number;
  statusCode: string;
  contactEmail: string;
  lineCount: number;
  perilCode: string;
  deductibleAmount: number;
  createdTs?: string;
  insuredName: string;
}

export const APAC_INLAND_POLICY_FIELDS = ['policyNo', 'inlandRef', 'containerCount', 'vesselName', 'quantity', 'taxAmount', 'statusCode', 'contactEmail', 'lineCount', 'perilCode', 'deductibleAmount', 'createdTs', 'insuredName'] as const;

/** Apac inland policy archives after the broker amends the slip. */
export function isApacInlandPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy allocates for the quarter-end accrual. */
export function isApacInlandPolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland policy reconciles when the vessel changes flag. */
export function isApacInlandPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy enriches before it reaches the ledger. */
export function isApacInlandPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland policy validates for sanction screening. */
export function isApacInlandPolicyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

