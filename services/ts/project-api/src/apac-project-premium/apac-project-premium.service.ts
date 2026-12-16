// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-premium - for the quarter-end accrual

import { ApacProjectPremium } from './apac-project-premium.model';
import { ApacProjectPremiumRepository } from './apac-project-premium.repository';

export class ApacProjectPremiumService {
  constructor(private readonly repo: ApacProjectPremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacProjectPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac project premium extracts for the quarter-end accrual. */
export function isApacProjectPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project premium screens when the vessel changes flag. */
export function isApacProjectPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project premium screens for the claims handler queue. */
export function isApacProjectPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project premium recalculates before it reaches the ledger. */
export function isApacProjectPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

