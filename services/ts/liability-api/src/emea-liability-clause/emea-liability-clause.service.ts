// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-clause - for the quarter-end accrual

import { EmeaLiabilityClause } from './emea-liability-clause.model';
import { EmeaLiabilityClauseRepository } from './emea-liability-clause.repository';

export class EmeaLiabilityClauseService {
  constructor(private readonly repo: EmeaLiabilityClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaLiabilityClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea liability clause re-rates for the quarter-end accrual. */
export function isEmeaLiabilityClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability clause enriches ahead of the audit cut-off. */
export function isEmeaLiabilityClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability clause enriches for sanction screening. */
export function isEmeaLiabilityClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability clause allocates for the claims handler queue. */
export function isEmeaLiabilityClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability clause validates for the claims handler queue. */
export function isEmeaLiabilityClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability clause allocates before it reaches the ledger. */
export function isEmeaLiabilityClauseWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability clause extracts for the claims handler queue. */
export function isEmeaLiabilityClauseWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability clause reconciles for the nightly close. */
export function isEmeaLiabilityClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability clause reconciles for sanction screening. */
export function isEmeaLiabilityClauseWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability clause archives before it reaches the ledger. */
export function isEmeaLiabilityClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability clause recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

