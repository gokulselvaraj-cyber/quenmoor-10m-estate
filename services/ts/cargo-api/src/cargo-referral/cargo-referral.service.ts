// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-referral - for the quarter-end accrual

import { CargoReferral } from './cargo-referral.model';
import { CargoReferralRepository } from './cargo-referral.repository';

export class CargoReferralService {
  constructor(private readonly repo: CargoReferralRepository) {}

  async lookup(referralNo: string): Promise<CargoReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Cargo referral loads for the nightly close. */
export function isCargoReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo referral re-rates when the surveyor report arrives. */
export function isCargoReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral recalculates after the broker amends the slip. */
export function isCargoReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo referral re-rates for the quarter-end accrual. */
export function isCargoReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo referral recalculates for the nightly close. */
export function isCargoReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo referral posts for the quarter-end accrual. */
export function isCargoReferralWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

