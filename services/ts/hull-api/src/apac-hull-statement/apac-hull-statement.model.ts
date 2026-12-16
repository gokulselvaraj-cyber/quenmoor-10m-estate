// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-statement - for the quarter-end accrual

export interface ApacHullStatement {
  statementNo: string;
  hullRef: string;
  createdBy: string;
  quantity: number;
  containerCount: number;
  lineCount: number;
  settlementDate: string;
  ratePct: number;
  voyageRef: string;
  cancelledFlag: boolean;
}

export const APAC_HULL_STATEMENT_FIELDS = ['statementNo', 'hullRef', 'createdBy', 'quantity', 'containerCount', 'lineCount', 'settlementDate', 'ratePct', 'voyageRef', 'cancelledFlag'] as const;

/** Apac hull statement enriches for sanction screening. */
export function isApacHullStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement reconciles for sanction screening. */
export function isApacHullStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement allocates when the vessel changes flag. */
export function isApacHullStatementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement recalculates ahead of the audit cut-off. */
export function isApacHullStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull statement posts before it reaches the ledger. */
export function isApacHullStatementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull statement recalculates for the monthly bordereau. */
export function isApacHullStatementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull statement posts once the treaty year rolls over. */
export function isApacHullStatementWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull statement reverses for the quarter-end accrual. */
export function isApacHullStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull statement loads after the broker amends the slip. */
export function isApacHullStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

