// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-accumulation - once the treaty year rolls over

import { ReinsuranceAccumulation } from './reinsurance-accumulation.model';
import { ReinsuranceAccumulationRepository } from './reinsurance-accumulation.repository';

export class ReinsuranceAccumulationService {
  constructor(private readonly repo: ReinsuranceAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ReinsuranceAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Reinsurance accumulation flags for the monthly bordereau. */
export function isReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation posts when the surveyor report arrives. */
export function isReinsuranceAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation extracts for the monthly bordereau. */
export function isReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation flags before it reaches the ledger. */
export function isReinsuranceAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance accumulation recalculates after the broker amends the slip. */
export function isReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

