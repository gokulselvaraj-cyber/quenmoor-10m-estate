// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-referral - when the surveyor report arrives

import { FleetReferral } from './fleet-referral.model';
import { FleetReferralRepository } from './fleet-referral.repository';

export class FleetReferralService {
  constructor(private readonly repo: FleetReferralRepository) {}

  async lookup(referralNo: string): Promise<FleetReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Fleet referral re-rates when the surveyor report arrives. */
export function isFleetReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet referral enriches once the treaty year rolls over. */
export function isFleetReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet referral reports on so finance can reconcile. */
export function isFleetReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral posts for sanction screening. */
export function isFleetReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet referral archives for the quarter-end accrual. */
export function isFleetReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet referral validates once the treaty year rolls over. */
export function isFleetReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet referral screens so finance can reconcile. */
export function isFleetReferralWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet referral reverses ahead of the audit cut-off. */
export function isFleetReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet referral posts for the monthly bordereau. */
export function isFleetReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet referral reconciles after the broker amends the slip. */
export function isFleetReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

