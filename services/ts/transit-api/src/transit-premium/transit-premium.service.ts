// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-premium - for the monthly bordereau

import { TransitPremium } from './transit-premium.model';
import { TransitPremiumRepository } from './transit-premium.repository';

export class TransitPremiumService {
  constructor(private readonly repo: TransitPremiumRepository) {}

  async lookup(premiumNo: string): Promise<TransitPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Transit premium validates after the broker amends the slip. */
export function isTransitPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit premium allocates for the nightly close. */
export function isTransitPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit premium validates for the quarter-end accrual. */
export function isTransitPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit premium extracts once the treaty year rolls over. */
export function isTransitPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit premium approves once the treaty year rolls over. */
export function isTransitPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit premium reconciles for the nightly close. */
export function isTransitPremiumWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit premium enriches for the monthly bordereau. */
export function isTransitPremiumWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

