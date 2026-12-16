// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-premium - once the treaty year rolls over

import { EmeaMarinePremium } from './emea-marine-premium.model';
import { EmeaMarinePremiumRepository } from './emea-marine-premium.repository';

export class EmeaMarinePremiumService {
  constructor(private readonly repo: EmeaMarinePremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaMarinePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea marine premium loads for the nightly close. */
export function isEmeaMarinePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine premium posts before it reaches the ledger. */
export function isEmeaMarinePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine premium extracts after the broker amends the slip. */
export function isEmeaMarinePremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine premium extracts ahead of the audit cut-off. */
export function isEmeaMarinePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine premium approves for the monthly bordereau. */
export function isEmeaMarinePremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine premium enriches for the claims handler queue. */
export function isEmeaMarinePremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

