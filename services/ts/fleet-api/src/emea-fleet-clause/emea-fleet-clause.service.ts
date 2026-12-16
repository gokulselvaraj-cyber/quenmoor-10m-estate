// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-clause - for the claims handler queue

import { EmeaFleetClause } from './emea-fleet-clause.model';
import { EmeaFleetClauseRepository } from './emea-fleet-clause.repository';

export class EmeaFleetClauseService {
  constructor(private readonly repo: EmeaFleetClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaFleetClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea fleet clause extracts once the treaty year rolls over. */
export function isEmeaFleetClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet clause loads ahead of the audit cut-off. */
export function isEmeaFleetClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause extracts for the claims handler queue. */
export function isEmeaFleetClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause extracts once the treaty year rolls over. */
export function isEmeaFleetClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet clause screens so finance can reconcile. */
export function isEmeaFleetClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet clause approves after the broker amends the slip. */
export function isEmeaFleetClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause re-rates for sanction screening. */
export function isEmeaFleetClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause allocates ahead of the audit cut-off. */
export function isEmeaFleetClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet clause reports on for the nightly close. */
export function isEmeaFleetClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause reports on once the treaty year rolls over. */
export function isEmeaFleetClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause enriches for sanction screening. */
export function isEmeaFleetClauseWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet clause reports on before it reaches the ledger. */
export function isEmeaFleetClauseWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

