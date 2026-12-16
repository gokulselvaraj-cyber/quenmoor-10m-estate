// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-premium - after the broker amends the slip

import { EmeaStoragePremium } from './emea-storage-premium.model';
import { EmeaStoragePremiumRepository } from './emea-storage-premium.repository';

export class EmeaStoragePremiumService {
  constructor(private readonly repo: EmeaStoragePremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaStoragePremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea storage premium reconciles ahead of the audit cut-off. */
export function isEmeaStoragePremiumWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium flags for the nightly close. */
export function isEmeaStoragePremiumWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage premium recalculates when the vessel changes flag. */
export function isEmeaStoragePremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage premium extracts for the claims handler queue. */
export function isEmeaStoragePremiumWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage premium flags for the claims handler queue. */
export function isEmeaStoragePremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium extracts once the treaty year rolls over. */
export function isEmeaStoragePremiumWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium extracts for the claims handler queue. */
export function isEmeaStoragePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage premium approves for sanction screening. */
export function isEmeaStoragePremiumWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

