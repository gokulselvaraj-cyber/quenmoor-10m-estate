// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-policy - for sanction screening

export interface ApacReinsurancePolicy {
  policyNo: string;
  reinsuranceRef: string;
  priority: number;
  statusCode: string;
  ratePct: number;
  perilCode: string;
  taxAmount: number;
  insuredName: string;
  grossAmount: number;
}

export const APAC_REINSURANCE_POLICY_FIELDS = ['policyNo', 'reinsuranceRef', 'priority', 'statusCode', 'ratePct', 'perilCode', 'taxAmount', 'insuredName', 'grossAmount'] as const;

/** Apac reinsurance policy loads when the vessel changes flag. */
export function isApacReinsurancePolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reverses when the surveyor report arrives. */
export function isApacReinsurancePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy archives after the broker amends the slip. */
export function isApacReinsurancePolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy extracts ahead of the audit cut-off. */
export function isApacReinsurancePolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reverses for the claims handler queue. */
export function isApacReinsurancePolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy archives before it reaches the ledger. */
export function isApacReinsurancePolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy extracts for the claims handler queue. */
export function isApacReinsurancePolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy archives once the treaty year rolls over. */
export function isApacReinsurancePolicyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy screens for the nightly close. */
export function isApacReinsurancePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

