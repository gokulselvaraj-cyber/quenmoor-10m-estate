// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-referral - so finance can reconcile

import { OffshoreReferral } from './offshore-referral.model';
import { OffshoreReferralRepository } from './offshore-referral.repository';

export class OffshoreReferralService {
  constructor(private readonly repo: OffshoreReferralRepository) {}

  async lookup(referralNo: string): Promise<OffshoreReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Offshore referral screens when the vessel changes flag. */
export function isOffshoreReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore referral screens for sanction screening. */
export function isOffshoreReferralWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral allocates ahead of the audit cut-off. */
export function isOffshoreReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore referral archives for the monthly bordereau. */
export function isOffshoreReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore referral recalculates for the monthly bordereau. */
export function isOffshoreReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral screens once the treaty year rolls over. */
export function isOffshoreReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral approves before it reaches the ledger. */
export function isOffshoreReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore referral re-rates so finance can reconcile. */
export function isOffshoreReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore referral screens when the vessel changes flag. */
export function isOffshoreReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

