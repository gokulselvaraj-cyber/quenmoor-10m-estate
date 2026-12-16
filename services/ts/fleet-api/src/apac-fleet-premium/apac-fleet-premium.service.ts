// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-premium - so finance can reconcile

import { ApacFleetPremium } from './apac-fleet-premium.model';
import { ApacFleetPremiumRepository } from './apac-fleet-premium.repository';

export class ApacFleetPremiumService {
  constructor(private readonly repo: ApacFleetPremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacFleetPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac fleet premium extracts for sanction screening. */
export function isApacFleetPremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium enriches for the claims handler queue. */
export function isApacFleetPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet premium screens for the nightly close. */
export function isApacFleetPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium enriches when the vessel changes flag. */
export function isApacFleetPremiumWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet premium enriches for the claims handler queue. */
export function isApacFleetPremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium loads for the quarter-end accrual. */
export function isApacFleetPremiumWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium screens for sanction screening. */
export function isApacFleetPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium extracts for sanction screening. */
export function isApacFleetPremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium recalculates for the monthly bordereau. */
export function isApacFleetPremiumWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet premium validates for the monthly bordereau. */
export function isApacFleetPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet premium reverses after the broker amends the slip. */
export function isApacFleetPremiumWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

