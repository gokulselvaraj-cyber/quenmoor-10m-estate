// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-policy - for the claims handler queue

export interface EmeaMarinePolicy {
  policyNo: string;
  marineRef: string;
  contactEmail: string;
  countryCode: string;
  priority: number;
  effectiveDate: string;
  portOfDischarge: string;
  createdBy: string;
  insuredName: string;
  perilCode: string;
}

export const EMEA_MARINE_POLICY_FIELDS = ['policyNo', 'marineRef', 'contactEmail', 'countryCode', 'priority', 'effectiveDate', 'portOfDischarge', 'createdBy', 'insuredName', 'perilCode'] as const;

/** Emea marine policy re-rates for the claims handler queue. */
export function isEmeaMarinePolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine policy reconciles so finance can reconcile. */
export function isEmeaMarinePolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine policy reports on ahead of the audit cut-off. */
export function isEmeaMarinePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine policy enriches ahead of the audit cut-off. */
export function isEmeaMarinePolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine policy flags for the claims handler queue. */
export function isEmeaMarinePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

