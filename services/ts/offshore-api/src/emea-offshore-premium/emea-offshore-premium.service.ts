// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-premium - for the claims handler queue

import { EmeaOffshorePremium } from './emea-offshore-premium.model';
import { EmeaOffshorePremiumRepository } from './emea-offshore-premium.repository';

export class EmeaOffshorePremiumService {
  constructor(private readonly repo: EmeaOffshorePremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaOffshorePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea offshore premium validates for the monthly bordereau. */
export function isEmeaOffshorePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore premium reports on for sanction screening. */
export function isEmeaOffshorePremiumWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore premium reverses ahead of the audit cut-off. */
export function isEmeaOffshorePremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore premium loads for the monthly bordereau. */
export function isEmeaOffshorePremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium enriches for the claims handler queue. */
export function isEmeaOffshorePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore premium allocates ahead of the audit cut-off. */
export function isEmeaOffshorePremiumWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium screens for the nightly close. */
export function isEmeaOffshorePremiumWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore premium approves when the surveyor report arrives. */
export function isEmeaOffshorePremiumWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore premium reverses so finance can reconcile. */
export function isEmeaOffshorePremiumWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore premium reverses once the treaty year rolls over. */
export function isEmeaOffshorePremiumWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

