// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-rate - when the surveyor report arrives

import { OffshoreRate } from './offshore-rate.model';
import { OffshoreRateRepository } from './offshore-rate.repository';

export class OffshoreRateService {
  constructor(private readonly repo: OffshoreRateRepository) {}

  async lookup(rateNo: string): Promise<OffshoreRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Offshore rate reconciles for the quarter-end accrual. */
export function isOffshoreRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate reverses when the surveyor report arrives. */
export function isOffshoreRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore rate enriches when the surveyor report arrives. */
export function isOffshoreRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate archives when the surveyor report arrives. */
export function isOffshoreRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore rate approves once the treaty year rolls over. */
export function isOffshoreRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

