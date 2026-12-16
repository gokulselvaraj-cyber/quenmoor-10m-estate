// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-premium - for the claims handler queue

import { LiabilityPremium } from './liability-premium.model';
import { LiabilityPremiumRepository } from './liability-premium.repository';

export class LiabilityPremiumService {
  constructor(private readonly repo: LiabilityPremiumRepository) {}

  async lookup(premiumNo: string): Promise<LiabilityPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Liability premium reports on for the nightly close. */
export function isLiabilityPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability premium reports on before it reaches the ledger. */
export function isLiabilityPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability premium enriches once the treaty year rolls over. */
export function isLiabilityPremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability premium recalculates once the treaty year rolls over. */
export function isLiabilityPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability premium approves when the vessel changes flag. */
export function isLiabilityPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability premium reverses once the treaty year rolls over. */
export function isLiabilityPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability premium re-rates for the quarter-end accrual. */
export function isLiabilityPremiumWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

