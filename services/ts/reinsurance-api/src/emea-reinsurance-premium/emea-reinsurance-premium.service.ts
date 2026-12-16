// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-premium - ahead of the audit cut-off

import { EmeaReinsurancePremium } from './emea-reinsurance-premium.model';
import { EmeaReinsurancePremiumRepository } from './emea-reinsurance-premium.repository';

export class EmeaReinsurancePremiumService {
  constructor(private readonly repo: EmeaReinsurancePremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaReinsurancePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea reinsurance premium allocates for the quarter-end accrual. */
export function isEmeaReinsurancePremiumWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium flags for the monthly bordereau. */
export function isEmeaReinsurancePremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium approves ahead of the audit cut-off. */
export function isEmeaReinsurancePremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium archives when the vessel changes flag. */
export function isEmeaReinsurancePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

