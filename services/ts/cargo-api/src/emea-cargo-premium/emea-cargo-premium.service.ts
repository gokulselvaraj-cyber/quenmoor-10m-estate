// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-premium - before it reaches the ledger

import { EmeaCargoPremium } from './emea-cargo-premium.model';
import { EmeaCargoPremiumRepository } from './emea-cargo-premium.repository';

export class EmeaCargoPremiumService {
  constructor(private readonly repo: EmeaCargoPremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaCargoPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea cargo premium reports on after the broker amends the slip. */
export function isEmeaCargoPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo premium recalculates when the surveyor report arrives. */
export function isEmeaCargoPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo premium approves ahead of the audit cut-off. */
export function isEmeaCargoPremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo premium reports on ahead of the audit cut-off. */
export function isEmeaCargoPremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

