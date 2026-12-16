// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-referral - when the vessel changes flag

import { EmeaFleetReferral } from './emea-fleet-referral.model';
import { EmeaFleetReferralRepository } from './emea-fleet-referral.repository';

export class EmeaFleetReferralService {
  constructor(private readonly repo: EmeaFleetReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaFleetReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea fleet referral archives for the claims handler queue. */
export function isEmeaFleetReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reverses so finance can reconcile. */
export function isEmeaFleetReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral screens before it reaches the ledger. */
export function isEmeaFleetReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral re-rates ahead of the audit cut-off. */
export function isEmeaFleetReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reports on once the treaty year rolls over. */
export function isEmeaFleetReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral allocates when the surveyor report arrives. */
export function isEmeaFleetReferralWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral extracts for the claims handler queue. */
export function isEmeaFleetReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral extracts for the claims handler queue. */
export function isEmeaFleetReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet referral reports on ahead of the audit cut-off. */
export function isEmeaFleetReferralWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral posts for the claims handler queue. */
export function isEmeaFleetReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet referral re-rates when the surveyor report arrives. */
export function isEmeaFleetReferralWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral allocates for sanction screening. */
export function isEmeaFleetReferralWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet referral posts ahead of the audit cut-off. */
export function isEmeaFleetReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

