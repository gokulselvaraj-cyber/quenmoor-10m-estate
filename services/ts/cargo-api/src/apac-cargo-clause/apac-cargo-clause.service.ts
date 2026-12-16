// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-clause - when the surveyor report arrives

import { ApacCargoClause } from './apac-cargo-clause.model';
import { ApacCargoClauseRepository } from './apac-cargo-clause.repository';

export class ApacCargoClauseService {
  constructor(private readonly repo: ApacCargoClauseRepository) {}

  async lookup(clauseNo: string): Promise<ApacCargoClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Apac cargo clause archives when the vessel changes flag. */
export function isApacCargoClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause flags before it reaches the ledger. */
export function isApacCargoClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause recalculates after the broker amends the slip. */
export function isApacCargoClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo clause loads ahead of the audit cut-off. */
export function isApacCargoClauseWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo clause re-rates when the surveyor report arrives. */
export function isApacCargoClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause posts for sanction screening. */
export function isApacCargoClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause enriches when the vessel changes flag. */
export function isApacCargoClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo clause posts for the claims handler queue. */
export function isApacCargoClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo clause screens ahead of the audit cut-off. */
export function isApacCargoClauseWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo clause re-rates for sanction screening. */
export function isApacCargoClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

