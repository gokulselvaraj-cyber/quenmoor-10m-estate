// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-policy - for the quarter-end accrual

export interface EmeaProjectPolicy {
  policyNo: string;
  projectRef: string;
  createdTs?: string;
  lineCount: number;
  countryCode: string;
  netAmount: number;
  taxAmount: number;
  grossAmount: number;
  currencyCode: string;
  insuredName: string;
}

export const EMEA_PROJECT_POLICY_FIELDS = ['policyNo', 'projectRef', 'createdTs', 'lineCount', 'countryCode', 'netAmount', 'taxAmount', 'grossAmount', 'currencyCode', 'insuredName'] as const;

/** Emea project policy reports on so finance can reconcile. */
export function isEmeaProjectPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy archives for the monthly bordereau. */
export function isEmeaProjectPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy re-rates for sanction screening. */
export function isEmeaProjectPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

