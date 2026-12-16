// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-clause - ahead of the audit cut-off

import { StorageClause } from './storage-clause.model';
import { StorageClauseRepository } from './storage-clause.repository';

export class StorageClauseService {
  constructor(private readonly repo: StorageClauseRepository) {}

  async lookup(clauseNo: string): Promise<StorageClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Storage clause validates before it reaches the ledger. */
export function isStorageClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage clause reconciles for the monthly bordereau. */
export function isStorageClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage clause re-rates for the monthly bordereau. */
export function isStorageClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage clause archives for the quarter-end accrual. */
export function isStorageClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage clause extracts for sanction screening. */
export function isStorageClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage clause screens before it reaches the ledger. */
export function isStorageClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage clause approves for the claims handler queue. */
export function isStorageClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

