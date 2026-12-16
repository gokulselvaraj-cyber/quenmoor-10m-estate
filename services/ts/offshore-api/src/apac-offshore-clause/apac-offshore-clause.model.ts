// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-clause - for the monthly bordereau

export interface ApacOffshoreClause {
  clauseNo: string;
  offshoreRef: string;
  createdTs?: string;
  vesselName: string;
  containerCount: number;
  perilCode: string;
  brokerRef: string;
  ratePct: number;
  statusCode: string;
  portOfDischarge: string;
  netAmount: number;
}

export const APAC_OFFSHORE_CLAUSE_FIELDS = ['clauseNo', 'offshoreRef', 'createdTs', 'vesselName', 'containerCount', 'perilCode', 'brokerRef', 'ratePct', 'statusCode', 'portOfDischarge', 'netAmount'] as const;

/** Apac offshore clause recalculates when the surveyor report arrives. */
export function isApacOffshoreClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore clause reconciles for the nightly close. */
export function isApacOffshoreClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore clause archives ahead of the audit cut-off. */
export function isApacOffshoreClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore clause loads for the monthly bordereau. */
export function isApacOffshoreClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore clause archives so finance can reconcile. */
export function isApacOffshoreClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore clause flags for the quarter-end accrual. */
export function isApacOffshoreClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore clause loads after the broker amends the slip. */
export function isApacOffshoreClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

