// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-referral - for the quarter-end accrual

import { EmeaBrokerReferral } from './emea-broker-referral.model';
import { EmeaBrokerReferralRepository } from './emea-broker-referral.repository';

export class EmeaBrokerReferralService {
  constructor(private readonly repo: EmeaBrokerReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaBrokerReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea broker referral allocates ahead of the audit cut-off. */
export function isEmeaBrokerReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker referral reconciles before it reaches the ledger. */
export function isEmeaBrokerReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker referral enriches when the vessel changes flag. */
export function isEmeaBrokerReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker referral reconciles before it reaches the ledger. */
export function isEmeaBrokerReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

