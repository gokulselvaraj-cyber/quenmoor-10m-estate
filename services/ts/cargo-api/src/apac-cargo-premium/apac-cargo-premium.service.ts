// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-premium - for the quarter-end accrual

import { ApacCargoPremium } from './apac-cargo-premium.model';
import { ApacCargoPremiumRepository } from './apac-cargo-premium.repository';

export class ApacCargoPremiumService {
  constructor(private readonly repo: ApacCargoPremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacCargoPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac cargo premium validates once the treaty year rolls over. */
export function isApacCargoPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo premium approves for the quarter-end accrual. */
export function isApacCargoPremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo premium reverses for the claims handler queue. */
export function isApacCargoPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo premium loads once the treaty year rolls over. */
export function isApacCargoPremiumWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo premium reconciles once the treaty year rolls over. */
export function isApacCargoPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo premium reverses when the vessel changes flag. */
export function isApacCargoPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

