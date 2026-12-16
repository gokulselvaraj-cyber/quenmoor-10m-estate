// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-clause - after the broker amends the slip

export interface ApacCargoClause {
  clauseNo: string;
  cargoRef: string;
  remarks: string;
  lineCount: number;
  taxAmount: number;
  priority: number;
  brokerRef: string;
  countryCode: string;
  surveyorRef: string;
  treatyRef: string;
}

export const APAC_CARGO_CLAUSE_FIELDS = ['clauseNo', 'cargoRef', 'remarks', 'lineCount', 'taxAmount', 'priority', 'brokerRef', 'countryCode', 'surveyorRef', 'treatyRef'] as const;

/** Apac cargo clause screens ahead of the audit cut-off. */
export function isApacCargoClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo clause approves before it reaches the ledger. */
export function isApacCargoClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo clause screens for the quarter-end accrual. */
export function isApacCargoClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo clause re-rates before it reaches the ledger. */
export function isApacCargoClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause flags when the surveyor report arrives. */
export function isApacCargoClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo clause recalculates before it reaches the ledger. */
export function isApacCargoClauseWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo clause screens after the broker amends the slip. */
export function isApacCargoClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause archives after the broker amends the slip. */
export function isApacCargoClauseWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause enriches for the monthly bordereau. */
export function isApacCargoClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

