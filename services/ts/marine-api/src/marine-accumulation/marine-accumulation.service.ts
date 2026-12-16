// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-accumulation - after the broker amends the slip

import { MarineAccumulation } from './marine-accumulation.model';
import { MarineAccumulationRepository } from './marine-accumulation.repository';

export class MarineAccumulationService {
  constructor(private readonly repo: MarineAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<MarineAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Marine accumulation flags when the surveyor report arrives. */
export function isMarineAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine accumulation reconciles after the broker amends the slip. */
export function isMarineAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine accumulation screens when the vessel changes flag. */
export function isMarineAccumulationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine accumulation flags once the treaty year rolls over. */
export function isMarineAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine accumulation archives for the monthly bordereau. */
export function isMarineAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine accumulation recalculates when the vessel changes flag. */
export function isMarineAccumulationWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine accumulation allocates after the broker amends the slip. */
export function isMarineAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine accumulation flags for the quarter-end accrual. */
export function isMarineAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

