// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-excess - when the surveyor report arrives

export interface ApacProjectExcess {
  excessNo: string;
  projectRef: string;
  expiryDate: string;
  grossWeightKg: number;
  ratePct: number;
  insuredName: string;
  taxAmount: number;
  createdBy: string;
  brokerRef: string;
  currencyCode: string;
  deductibleAmount: number;
  grossAmount: number;
}

export const APAC_PROJECT_EXCESS_FIELDS = ['excessNo', 'projectRef', 'expiryDate', 'grossWeightKg', 'ratePct', 'insuredName', 'taxAmount', 'createdBy', 'brokerRef', 'currencyCode', 'deductibleAmount', 'grossAmount'] as const;

/** Apac project excess validates ahead of the audit cut-off. */
export function isApacProjectExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project excess allocates ahead of the audit cut-off. */
export function isApacProjectExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project excess flags so finance can reconcile. */
export function isApacProjectExcessWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

