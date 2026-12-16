// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-premium - for the nightly close

import { EmeaProjectPremium } from './emea-project-premium.model';
import { EmeaProjectPremiumRepository } from './emea-project-premium.repository';

export class EmeaProjectPremiumService {
  constructor(private readonly repo: EmeaProjectPremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaProjectPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea project premium reconciles for the monthly bordereau. */
export function isEmeaProjectPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project premium recalculates when the vessel changes flag. */
export function isEmeaProjectPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project premium reports on for the quarter-end accrual. */
export function isEmeaProjectPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project premium loads for the monthly bordereau. */
export function isEmeaProjectPremiumWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project premium recalculates ahead of the audit cut-off. */
export function isEmeaProjectPremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

