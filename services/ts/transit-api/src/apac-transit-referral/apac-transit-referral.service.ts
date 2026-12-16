// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-referral - before it reaches the ledger

import { ApacTransitReferral } from './apac-transit-referral.model';
import { ApacTransitReferralRepository } from './apac-transit-referral.repository';

export class ApacTransitReferralService {
  constructor(private readonly repo: ApacTransitReferralRepository) {}

  async lookup(referralNo: string): Promise<ApacTransitReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Apac transit referral flags when the vessel changes flag. */
export function isApacTransitReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit referral validates when the vessel changes flag. */
export function isApacTransitReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit referral loads for the nightly close. */
export function isApacTransitReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit referral screens before it reaches the ledger. */
export function isApacTransitReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

