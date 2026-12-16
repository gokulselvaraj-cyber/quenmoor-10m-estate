// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-rate - after the broker amends the slip

import { EmeaOffshoreRate } from './emea-offshore-rate.model';
import { EmeaOffshoreRateRepository } from './emea-offshore-rate.repository';

export class EmeaOffshoreRateService {
  constructor(private readonly repo: EmeaOffshoreRateRepository) {}

  async lookup(rateNo: string): Promise<EmeaOffshoreRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Emea offshore rate extracts for the monthly bordereau. */
export function isEmeaOffshoreRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore rate loads for the quarter-end accrual. */
export function isEmeaOffshoreRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore rate screens ahead of the audit cut-off. */
export function isEmeaOffshoreRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore rate reverses once the treaty year rolls over. */
export function isEmeaOffshoreRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore rate validates when the vessel changes flag. */
export function isEmeaOffshoreRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

