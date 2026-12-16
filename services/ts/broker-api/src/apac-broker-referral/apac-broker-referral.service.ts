// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-referral - ahead of the audit cut-off

import { ApacBrokerReferral } from './apac-broker-referral.model';
import { ApacBrokerReferralRepository } from './apac-broker-referral.repository';

export class ApacBrokerReferralService {
  constructor(private readonly repo: ApacBrokerReferralRepository) {}

  async lookup(referralNo: string): Promise<ApacBrokerReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Apac broker referral reports on for the monthly bordereau. */
export function isApacBrokerReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral approves so finance can reconcile. */
export function isApacBrokerReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker referral validates for the monthly bordereau. */
export function isApacBrokerReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker referral allocates when the vessel changes flag. */
export function isApacBrokerReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

