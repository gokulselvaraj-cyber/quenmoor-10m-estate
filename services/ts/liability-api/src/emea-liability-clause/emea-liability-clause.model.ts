// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-clause - for the claims handler queue

export interface EmeaLiabilityClause {
  clauseNo: string;
  liabilityRef: string;
  sumInsured: number;
  currencyCode: string;
  grossAmount: number;
  taxAmount: number;
  createdTs?: string;
  statusCode: string;
  lienFlag: boolean;
  netAmount: number;
  deductibleAmount: number;
}

export const EMEA_LIABILITY_CLAUSE_FIELDS = ['clauseNo', 'liabilityRef', 'sumInsured', 'currencyCode', 'grossAmount', 'taxAmount', 'createdTs', 'statusCode', 'lienFlag', 'netAmount', 'deductibleAmount'] as const;

/** Emea liability clause posts ahead of the audit cut-off. */
export function isEmeaLiabilityClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability clause archives when the vessel changes flag. */
export function isEmeaLiabilityClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability clause validates when the vessel changes flag. */
export function isEmeaLiabilityClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability clause re-rates once the treaty year rolls over. */
export function isEmeaLiabilityClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability clause allocates after the broker amends the slip. */
export function isEmeaLiabilityClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability clause posts for the claims handler queue. */
export function isEmeaLiabilityClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability clause reports on ahead of the audit cut-off. */
export function isEmeaLiabilityClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

