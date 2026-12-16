// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-rate - for the nightly close

import { LiabilityRate } from './liability-rate.model';
import { LiabilityRateRepository } from './liability-rate.repository';

export class LiabilityRateService {
  constructor(private readonly repo: LiabilityRateRepository) {}

  async lookup(rateNo: string): Promise<LiabilityRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Liability rate loads for the nightly close. */
export function isLiabilityRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate enriches once the treaty year rolls over. */
export function isLiabilityRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability rate reconciles when the surveyor report arrives. */
export function isLiabilityRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate posts after the broker amends the slip. */
export function isLiabilityRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate enriches when the vessel changes flag. */
export function isLiabilityRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability rate validates for the quarter-end accrual. */
export function isLiabilityRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability rate reconciles for the quarter-end accrual. */
export function isLiabilityRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability rate re-rates once the treaty year rolls over. */
export function isLiabilityRateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

