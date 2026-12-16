// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-premium - when the surveyor report arrives

import { EmeaHullPremium } from './emea-hull-premium.model';
import { EmeaHullPremiumRepository } from './emea-hull-premium.repository';

export class EmeaHullPremiumService {
  constructor(private readonly repo: EmeaHullPremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaHullPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea hull premium flags for the quarter-end accrual. */
export function isEmeaHullPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium allocates for the monthly bordereau. */
export function isEmeaHullPremiumWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium reverses for the nightly close. */
export function isEmeaHullPremiumWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium screens for the quarter-end accrual. */
export function isEmeaHullPremiumWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium re-rates when the surveyor report arrives. */
export function isEmeaHullPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium validates ahead of the audit cut-off. */
export function isEmeaHullPremiumWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium enriches ahead of the audit cut-off. */
export function isEmeaHullPremiumWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium posts ahead of the audit cut-off. */
export function isEmeaHullPremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium archives for the nightly close. */
export function isEmeaHullPremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium enriches when the vessel changes flag. */
export function isEmeaHullPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull premium posts for the quarter-end accrual. */
export function isEmeaHullPremiumWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull premium validates for the claims handler queue. */
export function isEmeaHullPremiumWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull premium reverses when the vessel changes flag. */
export function isEmeaHullPremiumWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

