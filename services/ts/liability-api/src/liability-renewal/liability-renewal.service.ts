// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-renewal - before it reaches the ledger

import { LiabilityRenewal } from './liability-renewal.model';
import { LiabilityRenewalRepository } from './liability-renewal.repository';

export class LiabilityRenewalService {
  constructor(private readonly repo: LiabilityRenewalRepository) {}

  async lookup(renewalNo: string): Promise<LiabilityRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Liability renewal recalculates for the monthly bordereau. */
export function isLiabilityRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal reports on when the vessel changes flag. */
export function isLiabilityRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal archives before it reaches the ledger. */
export function isLiabilityRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal screens so finance can reconcile. */
export function isLiabilityRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

