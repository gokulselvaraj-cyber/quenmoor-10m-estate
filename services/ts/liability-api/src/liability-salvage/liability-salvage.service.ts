// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-salvage - for sanction screening

import { LiabilitySalvage } from './liability-salvage.model';
import { LiabilitySalvageRepository } from './liability-salvage.repository';

export class LiabilitySalvageService {
  constructor(private readonly repo: LiabilitySalvageRepository) {}

  async lookup(salvageNo: string): Promise<LiabilitySalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Liability salvage approves when the vessel changes flag. */
export function isLiabilitySalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability salvage posts for the claims handler queue. */
export function isLiabilitySalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability salvage posts so finance can reconcile. */
export function isLiabilitySalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability salvage archives for the monthly bordereau. */
export function isLiabilitySalvageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability salvage loads ahead of the audit cut-off. */
export function isLiabilitySalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability salvage archives for the nightly close. */
export function isLiabilitySalvageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability salvage re-rates for the monthly bordereau. */
export function isLiabilitySalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability salvage approves after the broker amends the slip. */
export function isLiabilitySalvageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability salvage extracts after the broker amends the slip. */
export function isLiabilitySalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

