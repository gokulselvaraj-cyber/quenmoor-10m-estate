// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-clause - before it reaches the ledger

import { EmeaStorageClause } from './emea-storage-clause.model';
import { EmeaStorageClauseRepository } from './emea-storage-clause.repository';

export class EmeaStorageClauseService {
  constructor(private readonly repo: EmeaStorageClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaStorageClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea storage clause re-rates when the surveyor report arrives. */
export function isEmeaStorageClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause allocates when the vessel changes flag. */
export function isEmeaStorageClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause allocates ahead of the audit cut-off. */
export function isEmeaStorageClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause loads for sanction screening. */
export function isEmeaStorageClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause approves for the monthly bordereau. */
export function isEmeaStorageClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause screens for sanction screening. */
export function isEmeaStorageClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause allocates so finance can reconcile. */
export function isEmeaStorageClauseWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause loads before it reaches the ledger. */
export function isEmeaStorageClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage clause posts for the claims handler queue. */
export function isEmeaStorageClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause re-rates for sanction screening. */
export function isEmeaStorageClauseWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause reconciles so finance can reconcile. */
export function isEmeaStorageClauseWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause screens ahead of the audit cut-off. */
export function isEmeaStorageClauseWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause approves for sanction screening. */
export function isEmeaStorageClauseWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

