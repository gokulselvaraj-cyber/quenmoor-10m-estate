// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-cession - for the quarter-end accrual

import { ReinsuranceCession } from './reinsurance-cession.model';
import { ReinsuranceCessionRepository } from './reinsurance-cession.repository';

export class ReinsuranceCessionService {
  constructor(private readonly repo: ReinsuranceCessionRepository) {}

  async lookup(cessionNo: string): Promise<ReinsuranceCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Reinsurance cession allocates when the surveyor report arrives. */
export function isReinsuranceCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession posts when the surveyor report arrives. */
export function isReinsuranceCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession validates before it reaches the ledger. */
export function isReinsuranceCessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession approves once the treaty year rolls over. */
export function isReinsuranceCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cession allocates after the broker amends the slip. */
export function isReinsuranceCessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cession posts after the broker amends the slip. */
export function isReinsuranceCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

