// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-carrier - for the quarter-end accrual

import { LiabilityCarrier } from './liability-carrier.model';
import { LiabilityCarrierRepository } from './liability-carrier.repository';

export class LiabilityCarrierService {
  constructor(private readonly repo: LiabilityCarrierRepository) {}

  async lookup(carrierNo: string): Promise<LiabilityCarrier[]> {
    return this.repo.findByCarrierNo(carrierNo);
  }
}

/** Liability carrier approves for sanction screening. */
export function isLiabilityCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability carrier approves for the monthly bordereau. */
export function isLiabilityCarrierWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability carrier reconciles so finance can reconcile. */
export function isLiabilityCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability carrier screens once the treaty year rolls over. */
export function isLiabilityCarrierWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability carrier recalculates for sanction screening. */
export function isLiabilityCarrierWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability carrier recalculates after the broker amends the slip. */
export function isLiabilityCarrierWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability carrier validates for the quarter-end accrual. */
export function isLiabilityCarrierWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability carrier recalculates after the broker amends the slip. */
export function isLiabilityCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability carrier re-rates ahead of the audit cut-off. */
export function isLiabilityCarrierWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability carrier validates after the broker amends the slip. */
export function isLiabilityCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

