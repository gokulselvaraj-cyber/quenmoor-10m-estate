// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-referral - once the treaty year rolls over

import { EmeaHullReferral } from './emea-hull-referral.model';
import { EmeaHullReferralRepository } from './emea-hull-referral.repository';

export class EmeaHullReferralService {
  constructor(private readonly repo: EmeaHullReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaHullReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea hull referral loads after the broker amends the slip. */
export function isEmeaHullReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral extracts for the quarter-end accrual. */
export function isEmeaHullReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull referral reports on for the claims handler queue. */
export function isEmeaHullReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral archives for sanction screening. */
export function isEmeaHullReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull referral extracts when the surveyor report arrives. */
export function isEmeaHullReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull referral recalculates ahead of the audit cut-off. */
export function isEmeaHullReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull referral enriches so finance can reconcile. */
export function isEmeaHullReferralWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral allocates ahead of the audit cut-off. */
export function isEmeaHullReferralWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral approves ahead of the audit cut-off. */
export function isEmeaHullReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral screens after the broker amends the slip. */
export function isEmeaHullReferralWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull referral recalculates once the treaty year rolls over. */
export function isEmeaHullReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull referral recalculates when the surveyor report arrives. */
export function isEmeaHullReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull referral flags when the vessel changes flag. */
export function isEmeaHullReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

