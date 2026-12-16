// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-clause - for sanction screening

import { EmeaTransitClause } from './emea-transit-clause.model';
import { EmeaTransitClauseRepository } from './emea-transit-clause.repository';

export class EmeaTransitClauseService {
  constructor(private readonly repo: EmeaTransitClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaTransitClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea transit clause recalculates ahead of the audit cut-off. */
export function isEmeaTransitClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause extracts when the surveyor report arrives. */
export function isEmeaTransitClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit clause screens for the nightly close. */
export function isEmeaTransitClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause flags for the nightly close. */
export function isEmeaTransitClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit clause approves when the surveyor report arrives. */
export function isEmeaTransitClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

