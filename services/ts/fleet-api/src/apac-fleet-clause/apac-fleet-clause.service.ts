// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-clause - for the nightly close

import { ApacFleetClause } from './apac-fleet-clause.model';
import { ApacFleetClauseRepository } from './apac-fleet-clause.repository';

export class ApacFleetClauseService {
  constructor(private readonly repo: ApacFleetClauseRepository) {}

  async lookup(clauseNo: string): Promise<ApacFleetClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Apac fleet clause reverses for sanction screening. */
export function isApacFleetClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet clause extracts for the nightly close. */
export function isApacFleetClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet clause reconciles when the vessel changes flag. */
export function isApacFleetClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause extracts when the vessel changes flag. */
export function isApacFleetClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

