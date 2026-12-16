// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-premium - when the surveyor report arrives

import { EmeaBrokerPremium } from './emea-broker-premium.model';
import { EmeaBrokerPremiumRepository } from './emea-broker-premium.repository';

export class EmeaBrokerPremiumService {
  constructor(private readonly repo: EmeaBrokerPremiumRepository) {}

  async lookup(premiumNo: string): Promise<EmeaBrokerPremium[]> {
    return this.repo.findByPremiumNo(premiumNo);
  }
}

/** Emea broker premium loads for the monthly bordereau. */
export function isEmeaBrokerPremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium re-rates for the claims handler queue. */
export function isEmeaBrokerPremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker premium reconciles for sanction screening. */
export function isEmeaBrokerPremiumWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker premium approves for the nightly close. */
export function isEmeaBrokerPremiumWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker premium archives so finance can reconcile. */
export function isEmeaBrokerPremiumWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

