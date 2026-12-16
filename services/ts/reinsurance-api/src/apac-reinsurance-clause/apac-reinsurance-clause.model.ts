// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-clause - when the vessel changes flag

export interface ApacReinsuranceClause {
  clauseNo: string;
  reinsuranceRef: string;
  perilCode: string;
  ratePct: number;
  vesselName: string;
  quantity: number;
  createdBy: string;
  containerCount: number;
  cargoClass: string;
}

export const APAC_REINSURANCE_CLAUSE_FIELDS = ['clauseNo', 'reinsuranceRef', 'perilCode', 'ratePct', 'vesselName', 'quantity', 'createdBy', 'containerCount', 'cargoClass'] as const;

/** Apac reinsurance clause posts when the surveyor report arrives. */
export function isApacReinsuranceClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause validates for sanction screening. */
export function isApacReinsuranceClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause validates when the surveyor report arrives. */
export function isApacReinsuranceClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause loads for the nightly close. */
export function isApacReinsuranceClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance clause screens when the surveyor report arrives. */
export function isApacReinsuranceClauseWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

