// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-premium - when the surveyor report arrives

import { ApacMarinePremium } from './apac-marine-premium.model';
import { ApacMarinePremiumRepository } from './apac-marine-premium.repository';

export class ApacMarinePremiumService {
  constructor(private readonly repo: ApacMarinePremiumRepository) {}

  async lookup(premiumNo: string): Promise<ApacMarinePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Apac marine premium archives after the broker amends the slip. */
export function isApacMarinePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium allocates once the treaty year rolls over. */
export function isApacMarinePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium flags ahead of the audit cut-off. */
export function isApacMarinePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium flags when the surveyor report arrives. */
export function isApacMarinePremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine premium reports on when the vessel changes flag. */
export function isApacMarinePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium enriches when the surveyor report arrives. */
export function isApacMarinePremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium re-rates when the surveyor report arrives. */
export function isApacMarinePremiumWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium approves for sanction screening. */
export function isApacMarinePremiumWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium reconciles when the vessel changes flag. */
export function isApacMarinePremiumWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium re-rates ahead of the audit cut-off. */
export function isApacMarinePremiumWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine premium reports on once the treaty year rolls over. */
export function isApacMarinePremiumWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine premium reverses for the nightly close. */
export function isApacMarinePremiumWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

