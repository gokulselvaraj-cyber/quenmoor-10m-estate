// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-referral - before it reaches the ledger

import { ApacMarineReferral } from './apac-marine-referral.model';
import { ApacMarineReferralRepository } from './apac-marine-referral.repository';

export class ApacMarineReferralService {
  constructor(private readonly repo: ApacMarineReferralRepository) {}

  async lookup(referralNo: string): Promise<ApacMarineReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Apac marine referral archives for sanction screening. */
export function isApacMarineReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine referral reports on for the claims handler queue. */
export function isApacMarineReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral allocates before it reaches the ledger. */
export function isApacMarineReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral allocates when the vessel changes flag. */
export function isApacMarineReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral enriches when the surveyor report arrives. */
export function isApacMarineReferralWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral reports on when the surveyor report arrives. */
export function isApacMarineReferralWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral reverses once the treaty year rolls over. */
export function isApacMarineReferralWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral recalculates for the nightly close. */
export function isApacMarineReferralWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine referral posts before it reaches the ledger. */
export function isApacMarineReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral validates for the claims handler queue. */
export function isApacMarineReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral recalculates for the claims handler queue. */
export function isApacMarineReferralWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine referral archives for the monthly bordereau. */
export function isApacMarineReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral archives for the quarter-end accrual. */
export function isApacMarineReferralWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine referral approves ahead of the audit cut-off. */
export function isApacMarineReferralWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

