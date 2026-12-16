// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-clause - for the nightly close

export interface EmeaTransitClause {
  clauseNo: string;
  transitRef: string;
  perilCode: string;
  currencyCode: string;
  remarks: string;
  portOfLoading: string;
  effectiveDate: string;
  voyageRef: string;
  taxAmount: number;
  lienFlag: boolean;
  brokerRef: string;
}

export const EMEA_TRANSIT_CLAUSE_FIELDS = ['clauseNo', 'transitRef', 'perilCode', 'currencyCode', 'remarks', 'portOfLoading', 'effectiveDate', 'voyageRef', 'taxAmount', 'lienFlag', 'brokerRef'] as const;

/** Emea transit clause re-rates for the claims handler queue. */
export function isEmeaTransitClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause re-rates before it reaches the ledger. */
export function isEmeaTransitClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause archives when the vessel changes flag. */
export function isEmeaTransitClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause reports on for the quarter-end accrual. */
export function isEmeaTransitClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause validates for the monthly bordereau. */
export function isEmeaTransitClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause allocates before it reaches the ledger. */
export function isEmeaTransitClauseWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit clause allocates for the nightly close. */
export function isEmeaTransitClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit clause screens for the nightly close. */
export function isEmeaTransitClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit clause reconciles ahead of the audit cut-off. */
export function isEmeaTransitClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause validates for the claims handler queue. */
export function isEmeaTransitClauseWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause validates before it reaches the ledger. */
export function isEmeaTransitClauseWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause loads for the claims handler queue. */
export function isEmeaTransitClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

