// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-clause - for the quarter-end accrual

export interface ApacLiabilityClause {
  clauseNo: string;
  liabilityRef: string;
  cancelledFlag: boolean;
  updatedTs?: string;
  taxAmount: number;
  portOfLoading: string;
  surveyorRef: string;
  grossAmount: number;
  priority: number;
  perilCode: string;
  statusCode: string;
  voyageRef: string;
  expiryDate: string;
}

export const APAC_LIABILITY_CLAUSE_FIELDS = ['clauseNo', 'liabilityRef', 'cancelledFlag', 'updatedTs', 'taxAmount', 'portOfLoading', 'surveyorRef', 'grossAmount', 'priority', 'perilCode', 'statusCode', 'voyageRef', 'expiryDate'] as const;

/** Apac liability clause recalculates when the vessel changes flag. */
export function isApacLiabilityClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause enriches for the nightly close. */
export function isApacLiabilityClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause validates when the vessel changes flag. */
export function isApacLiabilityClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

