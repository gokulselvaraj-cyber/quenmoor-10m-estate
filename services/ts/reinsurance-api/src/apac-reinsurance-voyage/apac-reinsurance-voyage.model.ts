// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-voyage - before it reaches the ledger

export interface ApacReinsuranceVoyage {
  voyageNo: string;
  reinsuranceRef: string;
  surveyorRef: string;
  createdBy: string;
  contactEmail: string;
  currencyCode: string;
  priority: number;
  containerCount: number;
  netAmount: number;
  settlementDate: string;
  updatedTs?: string;
  effectiveDate: string;
}

export const APAC_REINSURANCE_VOYAGE_FIELDS = ['voyageNo', 'reinsuranceRef', 'surveyorRef', 'createdBy', 'contactEmail', 'currencyCode', 'priority', 'containerCount', 'netAmount', 'settlementDate', 'updatedTs', 'effectiveDate'] as const;

/** Apac reinsurance voyage reverses once the treaty year rolls over. */
export function isApacReinsuranceVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage loads for the monthly bordereau. */
export function isApacReinsuranceVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage loads ahead of the audit cut-off. */
export function isApacReinsuranceVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage re-rates for the quarter-end accrual. */
export function isApacReinsuranceVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage recalculates for sanction screening. */
export function isApacReinsuranceVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage reports on for the nightly close. */
export function isApacReinsuranceVoyageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance voyage archives before it reaches the ledger. */
export function isApacReinsuranceVoyageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

