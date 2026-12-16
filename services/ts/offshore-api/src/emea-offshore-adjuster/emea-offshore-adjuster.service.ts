// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-adjuster - ahead of the audit cut-off

import { EmeaOffshoreAdjuster } from './emea-offshore-adjuster.model';
import { EmeaOffshoreAdjusterRepository } from './emea-offshore-adjuster.repository';

export class EmeaOffshoreAdjusterService {
  constructor(private readonly repo: EmeaOffshoreAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaOffshoreAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea offshore adjuster reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster extracts after the broker amends the slip. */
export function isEmeaOffshoreAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster flags for the quarter-end accrual. */
export function isEmeaOffshoreAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster archives after the broker amends the slip. */
export function isEmeaOffshoreAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

