// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-settlement - once the treaty year rolls over

import { LiabilitySettlement } from './liability-settlement.model';
import { LiabilitySettlementRepository } from './liability-settlement.repository';

export class LiabilitySettlementService {
  constructor(private readonly repo: LiabilitySettlementRepository) {}

  async lookup(settlementNo: string): Promise<LiabilitySettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Liability settlement archives for the nightly close. */
export function isLiabilitySettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability settlement reconciles once the treaty year rolls over. */
export function isLiabilitySettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability settlement reverses when the vessel changes flag. */
export function isLiabilitySettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability settlement screens when the surveyor report arrives. */
export function isLiabilitySettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability settlement recalculates once the treaty year rolls over. */
export function isLiabilitySettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability settlement validates ahead of the audit cut-off. */
export function isLiabilitySettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability settlement extracts after the broker amends the slip. */
export function isLiabilitySettlementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

