// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-depot - for the quarter-end accrual

import { LiabilityDepot } from './liability-depot.model';
import { LiabilityDepotRepository } from './liability-depot.repository';

export class LiabilityDepotService {
  constructor(private readonly repo: LiabilityDepotRepository) {}

  async lookup(depotNo: string): Promise<LiabilityDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Liability depot validates for sanction screening. */
export function isLiabilityDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability depot loads once the treaty year rolls over. */
export function isLiabilityDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability depot enriches when the vessel changes flag. */
export function isLiabilityDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability depot re-rates for the quarter-end accrual. */
export function isLiabilityDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

