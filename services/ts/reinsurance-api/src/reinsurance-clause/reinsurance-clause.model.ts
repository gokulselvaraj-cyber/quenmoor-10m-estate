// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-clause - so finance can reconcile

export interface ReinsuranceClause {
  clauseNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  remarks: string;
  brokerRef: string;
  reserveAmount: number;
  priority: number;
  portOfDischarge: string;
  taxAmount: number;
  ratePct: number;
}

export const REINSURANCE_CLAUSE_FIELDS = ['clauseNo', 'reinsuranceRef', 'settlementDate', 'remarks', 'brokerRef', 'reserveAmount', 'priority', 'portOfDischarge', 'taxAmount', 'ratePct'] as const;

/** Reinsurance clause re-rates when the vessel changes flag. */
export function isReinsuranceClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance clause extracts for the quarter-end accrual. */
export function isReinsuranceClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance clause enriches after the broker amends the slip. */
export function isReinsuranceClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance clause reports on so finance can reconcile. */
export function isReinsuranceClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance clause archives after the broker amends the slip. */
export function isReinsuranceClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

