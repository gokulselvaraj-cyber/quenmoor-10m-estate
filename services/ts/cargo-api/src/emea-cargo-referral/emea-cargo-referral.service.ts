// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-referral - so finance can reconcile

import { EmeaCargoReferral } from './emea-cargo-referral.model';
import { EmeaCargoReferralRepository } from './emea-cargo-referral.repository';

export class EmeaCargoReferralService {
  constructor(private readonly repo: EmeaCargoReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaCargoReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea cargo referral screens after the broker amends the slip. */
export function isEmeaCargoReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral posts when the vessel changes flag. */
export function isEmeaCargoReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral reverses once the treaty year rolls over. */
export function isEmeaCargoReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo referral reconciles once the treaty year rolls over. */
export function isEmeaCargoReferralWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral enriches for the monthly bordereau. */
export function isEmeaCargoReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral re-rates after the broker amends the slip. */
export function isEmeaCargoReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo referral loads ahead of the audit cut-off. */
export function isEmeaCargoReferralWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo referral flags for sanction screening. */
export function isEmeaCargoReferralWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral reports on for sanction screening. */
export function isEmeaCargoReferralWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral reverses for the nightly close. */
export function isEmeaCargoReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral re-rates once the treaty year rolls over. */
export function isEmeaCargoReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo referral allocates when the vessel changes flag. */
export function isEmeaCargoReferralWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo referral loads for the monthly bordereau. */
export function isEmeaCargoReferralWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

