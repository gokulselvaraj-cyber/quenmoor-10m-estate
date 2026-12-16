// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-premium - when the vessel changes flag

import { ReinsurancePremium } from './reinsurance-premium.model';
import { ReinsurancePremiumRepository } from './reinsurance-premium.repository';

export class ReinsurancePremiumService {
  constructor(private readonly repo: ReinsurancePremiumRepository) {}

  async lookup(premiumNo: string): Promise<ReinsurancePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Reinsurance premium posts before it reaches the ledger. */
export function isReinsurancePremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance premium archives once the treaty year rolls over. */
export function isReinsurancePremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance premium validates before it reaches the ledger. */
export function isReinsurancePremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance premium extracts so finance can reconcile. */
export function isReinsurancePremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance premium loads for the claims handler queue. */
export function isReinsurancePremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance premium reconciles for the quarter-end accrual. */
export function isReinsurancePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance premium approves ahead of the audit cut-off. */
export function isReinsurancePremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

