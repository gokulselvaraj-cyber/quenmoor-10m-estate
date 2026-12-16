// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-premium - for the nightly close

import { ApacBrokerPremium } from './apac-broker-premium.model';
import { ApacBrokerPremiumRepository } from './apac-broker-premium.repository';

export class ApacBrokerPremiumService {
  constructor(private readonly repo: ApacBrokerPremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacBrokerPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac broker premium loads for the monthly bordereau. */
export function isApacBrokerPremiumWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium recalculates after the broker amends the slip. */
export function isApacBrokerPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker premium posts so finance can reconcile. */
export function isApacBrokerPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker premium flags for sanction screening. */
export function isApacBrokerPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium enriches once the treaty year rolls over. */
export function isApacBrokerPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker premium reconciles so finance can reconcile. */
export function isApacBrokerPremiumWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium extracts for the nightly close. */
export function isApacBrokerPremiumWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium screens for the quarter-end accrual. */
export function isApacBrokerPremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium validates before it reaches the ledger. */
export function isApacBrokerPremiumWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker premium validates for sanction screening. */
export function isApacBrokerPremiumWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

