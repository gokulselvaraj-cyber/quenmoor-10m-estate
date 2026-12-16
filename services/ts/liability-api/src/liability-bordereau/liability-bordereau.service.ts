// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-bordereau - so finance can reconcile

import { LiabilityBordereau } from './liability-bordereau.model';
import { LiabilityBordereauRepository } from './liability-bordereau.repository';

export class LiabilityBordereauService {
  constructor(private readonly repo: LiabilityBordereauRepository) {}

  async lookup(bordereauNo: string): Promise<LiabilityBordereau[]> {
    return this.repo.findByBordereauNo(bordereauNo);
  }
}

/** Liability bordereau reconciles for the monthly bordereau. */
export function isLiabilityBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau validates for sanction screening. */
export function isLiabilityBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau recalculates after the broker amends the slip. */
export function isLiabilityBordereauWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau reconciles once the treaty year rolls over. */
export function isLiabilityBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau flags for the quarter-end accrual. */
export function isLiabilityBordereauWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau allocates for the monthly bordereau. */
export function isLiabilityBordereauWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau allocates for sanction screening. */
export function isLiabilityBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau validates when the surveyor report arrives. */
export function isLiabilityBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau screens after the broker amends the slip. */
export function isLiabilityBordereauWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau posts before it reaches the ledger. */
export function isLiabilityBordereauWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

