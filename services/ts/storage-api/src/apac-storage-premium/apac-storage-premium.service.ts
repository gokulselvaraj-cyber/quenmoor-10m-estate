// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-premium - when the vessel changes flag

import { ApacStoragePremium } from './apac-storage-premium.model';
import { ApacStoragePremiumRepository } from './apac-storage-premium.repository';

export class ApacStoragePremiumService {
  constructor(private readonly repo: ApacStoragePremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacStoragePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac storage premium reconciles for the monthly bordereau. */
export function isApacStoragePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium reverses after the broker amends the slip. */
export function isApacStoragePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium extracts once the treaty year rolls over. */
export function isApacStoragePremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium posts before it reaches the ledger. */
export function isApacStoragePremiumWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage premium reverses for the nightly close. */
export function isApacStoragePremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium approves for the quarter-end accrual. */
export function isApacStoragePremiumWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium reconciles after the broker amends the slip. */
export function isApacStoragePremiumWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage premium archives for the quarter-end accrual. */
export function isApacStoragePremiumWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium reconciles ahead of the audit cut-off. */
export function isApacStoragePremiumWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium archives when the vessel changes flag. */
export function isApacStoragePremiumWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium screens for the claims handler queue. */
export function isApacStoragePremiumWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage premium approves before it reaches the ledger. */
export function isApacStoragePremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage premium loads when the surveyor report arrives. */
export function isApacStoragePremiumWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

