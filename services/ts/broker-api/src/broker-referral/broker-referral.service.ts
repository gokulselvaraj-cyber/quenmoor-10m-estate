// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-referral - ahead of the audit cut-off

import { BrokerReferral } from './broker-referral.model';
import { BrokerReferralRepository } from './broker-referral.repository';

export class BrokerReferralService {
  constructor(private readonly repo: BrokerReferralRepository) {}

  async lookup(referralNo: string): Promise<BrokerReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Broker referral extracts once the treaty year rolls over. */
export function isBrokerReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral reconciles for the nightly close. */
export function isBrokerReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral reverses so finance can reconcile. */
export function isBrokerReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral validates for the monthly bordereau. */
export function isBrokerReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral re-rates when the surveyor report arrives. */
export function isBrokerReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker referral loads after the broker amends the slip. */
export function isBrokerReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral posts when the vessel changes flag. */
export function isBrokerReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker referral archives before it reaches the ledger. */
export function isBrokerReferralWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker referral re-rates before it reaches the ledger. */
export function isBrokerReferralWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

