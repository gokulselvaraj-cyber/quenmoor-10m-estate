// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-premium - for the quarter-end accrual

import { EmeaInlandPremium } from './emea-inland-premium.model';
import { EmeaInlandPremiumRepository } from './emea-inland-premium.repository';

export class EmeaInlandPremiumService {
  constructor(private readonly repo: EmeaInlandPremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaInlandPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea inland premium archives ahead of the audit cut-off. */
export function isEmeaInlandPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland premium enriches after the broker amends the slip. */
export function isEmeaInlandPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland premium re-rates ahead of the audit cut-off. */
export function isEmeaInlandPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland premium screens for sanction screening. */
export function isEmeaInlandPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland premium reports on once the treaty year rolls over. */
export function isEmeaInlandPremiumWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland premium screens after the broker amends the slip. */
export function isEmeaInlandPremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

