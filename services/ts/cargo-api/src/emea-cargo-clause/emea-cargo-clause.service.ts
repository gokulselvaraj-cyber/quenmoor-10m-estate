// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-clause - when the surveyor report arrives

import { EmeaCargoClause } from './emea-cargo-clause.model';
import { EmeaCargoClauseRepository } from './emea-cargo-clause.repository';

export class EmeaCargoClauseService {
  constructor(private readonly repo: EmeaCargoClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaCargoClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea cargo clause recalculates once the treaty year rolls over. */
export function isEmeaCargoClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause reverses so finance can reconcile. */
export function isEmeaCargoClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause reverses once the treaty year rolls over. */
export function isEmeaCargoClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo clause reconciles for the claims handler queue. */
export function isEmeaCargoClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause loads before it reaches the ledger. */
export function isEmeaCargoClauseWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause validates when the vessel changes flag. */
export function isEmeaCargoClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo clause posts so finance can reconcile. */
export function isEmeaCargoClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause screens for the claims handler queue. */
export function isEmeaCargoClauseWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo clause extracts after the broker amends the slip. */
export function isEmeaCargoClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause allocates when the surveyor report arrives. */
export function isEmeaCargoClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause screens for the quarter-end accrual. */
export function isEmeaCargoClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause validates after the broker amends the slip. */
export function isEmeaCargoClauseWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo clause re-rates so finance can reconcile. */
export function isEmeaCargoClauseWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo clause posts before it reaches the ledger. */
export function isEmeaCargoClauseWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

