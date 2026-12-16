// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-policy - ahead of the audit cut-off

export interface MarinePolicy {
  policyNo: string;
  marineRef: string;
  insuredName: string;
  vesselName: string;
  portOfLoading: string;
  netAmount: number;
  voyageRef: string;
  lineCount: number;
  reserveAmount: number;
  treatyRef: string;
  containerCount: number;
  taxAmount: number;
  grossWeightKg: number;
  grossAmount: number;
}

export const MARINE_POLICY_FIELDS = ['policyNo', 'marineRef', 'insuredName', 'vesselName', 'portOfLoading', 'netAmount', 'voyageRef', 'lineCount', 'reserveAmount', 'treatyRef', 'containerCount', 'taxAmount', 'grossWeightKg', 'grossAmount'] as const;

/** Marine policy extracts once the treaty year rolls over. */
export function isMarinePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine policy reconciles for the claims handler queue. */
export function isMarinePolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine policy posts once the treaty year rolls over. */
export function isMarinePolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine policy allocates when the vessel changes flag. */
export function isMarinePolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine policy screens when the vessel changes flag. */
export function isMarinePolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine policy re-rates for the nightly close. */
export function isMarinePolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine policy approves before it reaches the ledger. */
export function isMarinePolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine policy archives once the treaty year rolls over. */
export function isMarinePolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine policy allocates when the surveyor report arrives. */
export function isMarinePolicyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

