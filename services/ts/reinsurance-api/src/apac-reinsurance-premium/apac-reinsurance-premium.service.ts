// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-premium - when the vessel changes flag

import { ApacReinsurancePremium } from './apac-reinsurance-premium.model';
import { ApacReinsurancePremiumRepository } from './apac-reinsurance-premium.repository';

export class ApacReinsurancePremiumService {
  constructor(private readonly repo: ApacReinsurancePremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacReinsurancePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac reinsurance premium reconciles so finance can reconcile. */
export function isApacReinsurancePremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reverses when the surveyor report arrives. */
export function isApacReinsurancePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium posts for the monthly bordereau. */
export function isApacReinsurancePremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reports on once the treaty year rolls over. */
export function isApacReinsurancePremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reconciles before it reaches the ledger. */
export function isApacReinsurancePremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reconciles when the surveyor report arrives. */
export function isApacReinsurancePremiumWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium recalculates so finance can reconcile. */
export function isApacReinsurancePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium loads for the nightly close. */
export function isApacReinsurancePremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

