// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-cession - before it reaches the ledger

import { LiabilityCession } from './liability-cession.model';
import { LiabilityCessionRepository } from './liability-cession.repository';

export class LiabilityCessionService {
  constructor(private readonly repo: LiabilityCessionRepository) {}

  async lookup(cessionNo: string): Promise<LiabilityCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Liability cession reconciles after the broker amends the slip. */
export function isLiabilityCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cession allocates for the claims handler queue. */
export function isLiabilityCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cession archives when the surveyor report arrives. */
export function isLiabilityCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cession reports on when the vessel changes flag. */
export function isLiabilityCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cession posts for sanction screening. */
export function isLiabilityCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cession reverses when the surveyor report arrives. */
export function isLiabilityCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cession reconciles for the quarter-end accrual. */
export function isLiabilityCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

