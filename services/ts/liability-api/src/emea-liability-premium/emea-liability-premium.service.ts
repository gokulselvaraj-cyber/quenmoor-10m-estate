// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-premium - so finance can reconcile

import { EmeaLiabilityPremium } from './emea-liability-premium.model';
import { EmeaLiabilityPremiumRepository } from './emea-liability-premium.repository';

export class EmeaLiabilityPremiumService {
  constructor(private readonly repo: EmeaLiabilityPremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaLiabilityPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea liability premium allocates for the quarter-end accrual. */
export function isEmeaLiabilityPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium approves after the broker amends the slip. */
export function isEmeaLiabilityPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium screens after the broker amends the slip. */
export function isEmeaLiabilityPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium enriches once the treaty year rolls over. */
export function isEmeaLiabilityPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability premium validates for the nightly close. */
export function isEmeaLiabilityPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium approves after the broker amends the slip. */
export function isEmeaLiabilityPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability premium posts for the nightly close. */
export function isEmeaLiabilityPremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

