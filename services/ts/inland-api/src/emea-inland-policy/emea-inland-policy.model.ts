// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-policy - when the vessel changes flag

export interface EmeaInlandPolicy {
  policyNo: string;
  inlandRef: string;
  grossAmount: number;
  createdTs?: string;
  vesselName: string;
  currencyCode: string;
  cancelledFlag: boolean;
  lienFlag: boolean;
  deductibleAmount: number;
  perilCode: string;
  ratePct: number;
  countryCode: string;
  brokerRef: string;
}

export const EMEA_INLAND_POLICY_FIELDS = ['policyNo', 'inlandRef', 'grossAmount', 'createdTs', 'vesselName', 'currencyCode', 'cancelledFlag', 'lienFlag', 'deductibleAmount', 'perilCode', 'ratePct', 'countryCode', 'brokerRef'] as const;

/** Emea inland policy recalculates when the vessel changes flag. */
export function isEmeaInlandPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland policy reports on for sanction screening. */
export function isEmeaInlandPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy reports on once the treaty year rolls over. */
export function isEmeaInlandPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland policy archives so finance can reconcile. */
export function isEmeaInlandPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy posts after the broker amends the slip. */
export function isEmeaInlandPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland policy enriches when the surveyor report arrives. */
export function isEmeaInlandPolicyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland policy extracts for the quarter-end accrual. */
export function isEmeaInlandPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy archives after the broker amends the slip. */
export function isEmeaInlandPolicyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

