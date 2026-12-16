// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-voyage - so finance can reconcile

import { LiabilityVoyage } from './liability-voyage.model';
import { LiabilityVoyageRepository } from './liability-voyage.repository';

export class LiabilityVoyageService {
  constructor(private readonly repo: LiabilityVoyageRepository) {}

  async lookup(voyageNo: string): Promise<LiabilityVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Liability voyage enriches before it reaches the ledger. */
export function isLiabilityVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability voyage allocates for the nightly close. */
export function isLiabilityVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability voyage reverses after the broker amends the slip. */
export function isLiabilityVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability voyage validates for the quarter-end accrual. */
export function isLiabilityVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

