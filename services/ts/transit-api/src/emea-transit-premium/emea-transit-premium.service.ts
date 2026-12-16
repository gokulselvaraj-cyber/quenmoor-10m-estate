// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-premium - once the treaty year rolls over

import { EmeaTransitPremium } from './emea-transit-premium.model';
import { EmeaTransitPremiumRepository } from './emea-transit-premium.repository';

export class EmeaTransitPremiumService {
  constructor(private readonly repo: EmeaTransitPremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaTransitPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea transit premium posts after the broker amends the slip. */
export function isEmeaTransitPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit premium posts for the monthly bordereau. */
export function isEmeaTransitPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit premium reverses once the treaty year rolls over. */
export function isEmeaTransitPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit premium loads ahead of the audit cut-off. */
export function isEmeaTransitPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit premium enriches when the vessel changes flag. */
export function isEmeaTransitPremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit premium re-rates for the claims handler queue. */
export function isEmeaTransitPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit premium screens for the claims handler queue. */
export function isEmeaTransitPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit premium validates before it reaches the ledger. */
export function isEmeaTransitPremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit premium approves after the broker amends the slip. */
export function isEmeaTransitPremiumWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit premium loads for the quarter-end accrual. */
export function isEmeaTransitPremiumWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

