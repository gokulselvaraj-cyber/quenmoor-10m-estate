// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-premium - after the broker amends the slip

import { EmeaFleetPremium } from './emea-fleet-premium.model';
import { EmeaFleetPremiumRepository } from './emea-fleet-premium.repository';

export class EmeaFleetPremiumService {
  constructor(private readonly repo: EmeaFleetPremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaFleetPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea fleet premium validates for the nightly close. */
export function isEmeaFleetPremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium recalculates for the claims handler queue. */
export function isEmeaFleetPremiumWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet premium reconciles after the broker amends the slip. */
export function isEmeaFleetPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet premium recalculates so finance can reconcile. */
export function isEmeaFleetPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet premium extracts for sanction screening. */
export function isEmeaFleetPremiumWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet premium validates for the claims handler queue. */
export function isEmeaFleetPremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet premium enriches for the claims handler queue. */
export function isEmeaFleetPremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

