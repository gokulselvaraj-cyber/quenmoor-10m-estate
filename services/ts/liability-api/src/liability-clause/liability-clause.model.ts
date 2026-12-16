// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-clause - for the quarter-end accrual

export interface LiabilityClause {
  clauseNo: string;
  liabilityRef: string;
  sumInsured: number;
  treatyRef: string;
  reserveAmount: number;
  currencyCode: string;
  insuredName: string;
  statusCode: string;
  ratePct: number;
}

export const LIABILITY_CLAUSE_FIELDS = ['clauseNo', 'liabilityRef', 'sumInsured', 'treatyRef', 'reserveAmount', 'currencyCode', 'insuredName', 'statusCode', 'ratePct'] as const;

/** Liability clause re-rates so finance can reconcile. */
export function isLiabilityClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability clause enriches for the monthly bordereau. */
export function isLiabilityClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause loads for the quarter-end accrual. */
export function isLiabilityClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability clause approves for the quarter-end accrual. */
export function isLiabilityClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability clause reconciles for the quarter-end accrual. */
export function isLiabilityClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability clause validates for the nightly close. */
export function isLiabilityClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability clause flags when the surveyor report arrives. */
export function isLiabilityClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause posts so finance can reconcile. */
export function isLiabilityClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability clause validates for the quarter-end accrual. */
export function isLiabilityClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause screens for sanction screening. */
export function isLiabilityClauseWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause archives for sanction screening. */
export function isLiabilityClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability clause posts for the claims handler queue. */
export function isLiabilityClauseWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

