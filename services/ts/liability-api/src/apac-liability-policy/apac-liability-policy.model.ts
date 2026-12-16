// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-policy - ahead of the audit cut-off

export interface ApacLiabilityPolicy {
  policyNo: string;
  liabilityRef: string;
  ratePct: number;
  updatedTs?: string;
  settlementDate: string;
  portOfDischarge: string;
  createdTs?: string;
  createdBy: string;
  contactEmail: string;
  remarks: string;
  lienFlag: boolean;
  priority: number;
}

export const APAC_LIABILITY_POLICY_FIELDS = ['policyNo', 'liabilityRef', 'ratePct', 'updatedTs', 'settlementDate', 'portOfDischarge', 'createdTs', 'createdBy', 'contactEmail', 'remarks', 'lienFlag', 'priority'] as const;

/** Apac liability policy archives when the surveyor report arrives. */
export function isApacLiabilityPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability policy reconciles for the claims handler queue. */
export function isApacLiabilityPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy re-rates for the nightly close. */
export function isApacLiabilityPolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy enriches for the nightly close. */
export function isApacLiabilityPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy reverses for the nightly close. */
export function isApacLiabilityPolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability policy extracts for sanction screening. */
export function isApacLiabilityPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy posts after the broker amends the slip. */
export function isApacLiabilityPolicyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

