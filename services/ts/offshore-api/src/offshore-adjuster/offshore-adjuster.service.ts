// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-adjuster - for the quarter-end accrual

import { OffshoreAdjuster } from './offshore-adjuster.model';
import { OffshoreAdjusterRepository } from './offshore-adjuster.repository';

export class OffshoreAdjusterService {
  constructor(private readonly repo: OffshoreAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<OffshoreAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Offshore adjuster reverses for sanction screening. */
export function isOffshoreAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore adjuster flags when the surveyor report arrives. */
export function isOffshoreAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore adjuster reconciles after the broker amends the slip. */
export function isOffshoreAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore adjuster reverses before it reaches the ledger. */
export function isOffshoreAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore adjuster validates for the claims handler queue. */
export function isOffshoreAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

