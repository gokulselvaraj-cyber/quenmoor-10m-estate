// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-referral - ahead of the audit cut-off

import { ApacHullReferral } from './apac-hull-referral.model';
import { ApacHullReferralRepository } from './apac-hull-referral.repository';

export class ApacHullReferralService {
  constructor(private readonly repo: ApacHullReferralRepository) {}

  async lookup(referralNo: string): Promise<ApacHullReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Apac hull referral allocates for the claims handler queue. */
export function isApacHullReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull referral reverses once the treaty year rolls over. */
export function isApacHullReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull referral approves for the claims handler queue. */
export function isApacHullReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull referral approves when the vessel changes flag. */
export function isApacHullReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

