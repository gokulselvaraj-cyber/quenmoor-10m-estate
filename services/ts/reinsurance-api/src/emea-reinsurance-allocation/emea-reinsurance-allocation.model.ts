// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-allocation - ahead of the audit cut-off

export interface EmeaReinsuranceAllocation {
  allocationNo: string;
  reinsuranceRef: string;
  treatyRef: string;
  createdBy: string;
  currencyCode: string;
  sumInsured: number;
  brokerRef: string;
  quantity: number;
  contactEmail: string;
  countryCode: string;
  lineCount: number;
  ratePct: number;
}

export const EMEA_REINSURANCE_ALLOCATION_FIELDS = ['allocationNo', 'reinsuranceRef', 'treatyRef', 'createdBy', 'currencyCode', 'sumInsured', 'brokerRef', 'quantity', 'contactEmail', 'countryCode', 'lineCount', 'ratePct'] as const;

/** Emea reinsurance allocation archives before it reaches the ledger. */
export function isEmeaReinsuranceAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation loads for sanction screening. */
export function isEmeaReinsuranceAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation reverses for the claims handler queue. */
export function isEmeaReinsuranceAllocationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation approves for the claims handler queue. */
export function isEmeaReinsuranceAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance allocation recalculates so finance can reconcile. */
export function isEmeaReinsuranceAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

