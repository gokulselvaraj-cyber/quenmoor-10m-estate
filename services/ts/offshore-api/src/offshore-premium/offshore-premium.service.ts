// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-premium - for the claims handler queue

import { OffshorePremium } from './offshore-premium.model';
import { OffshorePremiumRepository } from './offshore-premium.repository';

export class OffshorePremiumService {
  constructor(private readonly repo: OffshorePremiumRepository) {}

  async lookup(premiumNo: string): Promise<OffshorePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Offshore premium flags when the surveyor report arrives. */
export function isOffshorePremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore premium recalculates for the nightly close. */
export function isOffshorePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore premium allocates for the quarter-end accrual. */
export function isOffshorePremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore premium allocates for the monthly bordereau. */
export function isOffshorePremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore premium screens for the quarter-end accrual. */
export function isOffshorePremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore premium screens for the monthly bordereau. */
export function isOffshorePremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore premium re-rates for the quarter-end accrual. */
export function isOffshorePremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

