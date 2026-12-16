// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-referral - when the vessel changes flag

import { EmeaReinsuranceReferral } from './emea-reinsurance-referral.model';
import { EmeaReinsuranceReferralRepository } from './emea-reinsurance-referral.repository';

export class EmeaReinsuranceReferralService {
  constructor(private readonly repo: EmeaReinsuranceReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaReinsuranceReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea reinsurance referral reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral re-rates for the nightly close. */
export function isEmeaReinsuranceReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral posts when the vessel changes flag. */
export function isEmeaReinsuranceReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral loads after the broker amends the slip. */
export function isEmeaReinsuranceReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral enriches when the surveyor report arrives. */
export function isEmeaReinsuranceReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral validates once the treaty year rolls over. */
export function isEmeaReinsuranceReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral approves ahead of the audit cut-off. */
export function isEmeaReinsuranceReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceReferralWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral approves before it reaches the ledger. */
export function isEmeaReinsuranceReferralWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral reconciles so finance can reconcile. */
export function isEmeaReinsuranceReferralWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance referral validates when the surveyor report arrives. */
export function isEmeaReinsuranceReferralWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

