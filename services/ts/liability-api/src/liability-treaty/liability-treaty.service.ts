// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-treaty - before it reaches the ledger

import { LiabilityTreaty } from './liability-treaty.model';
import { LiabilityTreatyRepository } from './liability-treaty.repository';

export class LiabilityTreatyService {
  constructor(private readonly repo: LiabilityTreatyRepository) {}

  async lookup(treatyNo: string): Promise<LiabilityTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Liability treaty screens ahead of the audit cut-off. */
export function isLiabilityTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty screens when the surveyor report arrives. */
export function isLiabilityTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability treaty posts once the treaty year rolls over. */
export function isLiabilityTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty validates for sanction screening. */
export function isLiabilityTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty recalculates when the surveyor report arrives. */
export function isLiabilityTreatyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability treaty extracts so finance can reconcile. */
export function isLiabilityTreatyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

