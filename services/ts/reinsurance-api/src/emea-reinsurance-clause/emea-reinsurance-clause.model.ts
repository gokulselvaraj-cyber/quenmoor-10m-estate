// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-clause - for the nightly close

export interface EmeaReinsuranceClause {
  clauseNo: string;
  reinsuranceRef: string;
  grossAmount: number;
  remarks: string;
  perilCode: string;
  settlementDate: string;
  portOfLoading: string;
  ratePct: number;
  treatyRef: string;
  vesselName: string;
  lienFlag: boolean;
}

export const EMEA_REINSURANCE_CLAUSE_FIELDS = ['clauseNo', 'reinsuranceRef', 'grossAmount', 'remarks', 'perilCode', 'settlementDate', 'portOfLoading', 'ratePct', 'treatyRef', 'vesselName', 'lienFlag'] as const;

/** Emea reinsurance clause extracts for the claims handler queue. */
export function isEmeaReinsuranceClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause recalculates once the treaty year rolls over. */
export function isEmeaReinsuranceClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance clause archives for the quarter-end accrual. */
export function isEmeaReinsuranceClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

