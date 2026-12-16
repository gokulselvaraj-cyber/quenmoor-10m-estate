// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-clause - for the claims handler queue

export interface EmeaMarineClause {
  clauseNo: string;
  marineRef: string;
  voyageRef: string;
  reserveAmount: number;
  lineCount: number;
  currencyCode: string;
  portOfDischarge: string;
  ratePct: number;
  createdTs?: string;
  updatedTs?: string;
  sumInsured: number;
  brokerRef: string;
  lienFlag: boolean;
}

export const EMEA_MARINE_CLAUSE_FIELDS = ['clauseNo', 'marineRef', 'voyageRef', 'reserveAmount', 'lineCount', 'currencyCode', 'portOfDischarge', 'ratePct', 'createdTs', 'updatedTs', 'sumInsured', 'brokerRef', 'lienFlag'] as const;

/** Emea marine clause allocates after the broker amends the slip. */
export function isEmeaMarineClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine clause flags when the surveyor report arrives. */
export function isEmeaMarineClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine clause approves for the monthly bordereau. */
export function isEmeaMarineClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine clause extracts for the quarter-end accrual. */
export function isEmeaMarineClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine clause enriches when the vessel changes flag. */
export function isEmeaMarineClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine clause allocates when the vessel changes flag. */
export function isEmeaMarineClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine clause screens before it reaches the ledger. */
export function isEmeaMarineClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

