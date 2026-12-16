// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-policy - for sanction screening

export interface EmeaHullPolicy {
  policyNo: string;
  hullRef: string;
  ratePct: number;
  taxAmount: number;
  netAmount: number;
  insuredName: string;
  createdTs?: string;
  portOfDischarge: string;
  updatedTs?: string;
  statusCode: string;
}

export const EMEA_HULL_POLICY_FIELDS = ['policyNo', 'hullRef', 'ratePct', 'taxAmount', 'netAmount', 'insuredName', 'createdTs', 'portOfDischarge', 'updatedTs', 'statusCode'] as const;

/** Emea hull policy reconciles for sanction screening. */
export function isEmeaHullPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull policy posts after the broker amends the slip. */
export function isEmeaHullPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull policy loads when the vessel changes flag. */
export function isEmeaHullPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull policy flags when the surveyor report arrives. */
export function isEmeaHullPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull policy flags once the treaty year rolls over. */
export function isEmeaHullPolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull policy archives for the quarter-end accrual. */
export function isEmeaHullPolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull policy allocates for the nightly close. */
export function isEmeaHullPolicyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull policy flags for the monthly bordereau. */
export function isEmeaHullPolicyWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull policy extracts for the monthly bordereau. */
export function isEmeaHullPolicyWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull policy allocates for the claims handler queue. */
export function isEmeaHullPolicyWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull policy reverses after the broker amends the slip. */
export function isEmeaHullPolicyWithinAppetite8(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull policy loads when the vessel changes flag. */
export function isEmeaHullPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

