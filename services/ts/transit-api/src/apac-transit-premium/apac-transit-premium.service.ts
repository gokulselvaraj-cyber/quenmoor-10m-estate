// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-premium - for sanction screening

import { ApacTransitPremium } from './apac-transit-premium.model';
import { ApacTransitPremiumRepository } from './apac-transit-premium.repository';

export class ApacTransitPremiumService {
  constructor(private readonly repo: ApacTransitPremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacTransitPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac transit premium posts for the monthly bordereau. */
export function isApacTransitPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit premium enriches for the quarter-end accrual. */
export function isApacTransitPremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit premium extracts once the treaty year rolls over. */
export function isApacTransitPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit premium approves for the nightly close. */
export function isApacTransitPremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit premium reverses so finance can reconcile. */
export function isApacTransitPremiumWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

