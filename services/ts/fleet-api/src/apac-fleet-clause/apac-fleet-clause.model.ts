// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-clause - for the quarter-end accrual

export interface ApacFleetClause {
  clauseNo: string;
  fleetRef: string;
  portOfLoading: string;
  lineCount: number;
  quantity: number;
  containerCount: number;
  countryCode: string;
  remarks: string;
  insuredName: string;
  createdTs?: string;
  deductibleAmount: number;
}

export const APAC_FLEET_CLAUSE_FIELDS = ['clauseNo', 'fleetRef', 'portOfLoading', 'lineCount', 'quantity', 'containerCount', 'countryCode', 'remarks', 'insuredName', 'createdTs', 'deductibleAmount'] as const;

/** Apac fleet clause extracts before it reaches the ledger. */
export function isApacFleetClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet clause screens for the monthly bordereau. */
export function isApacFleetClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet clause allocates for the quarter-end accrual. */
export function isApacFleetClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause validates for sanction screening. */
export function isApacFleetClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause screens for the quarter-end accrual. */
export function isApacFleetClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet clause recalculates so finance can reconcile. */
export function isApacFleetClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet clause reverses ahead of the audit cut-off. */
export function isApacFleetClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause loads once the treaty year rolls over. */
export function isApacFleetClauseWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause reports on for the nightly close. */
export function isApacFleetClauseWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

