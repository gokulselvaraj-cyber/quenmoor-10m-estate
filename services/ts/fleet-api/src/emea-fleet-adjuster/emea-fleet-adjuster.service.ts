// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-adjuster - before it reaches the ledger

import { EmeaFleetAdjuster } from './emea-fleet-adjuster.model';
import { EmeaFleetAdjusterRepository } from './emea-fleet-adjuster.repository';

export class EmeaFleetAdjusterService {
  constructor(private readonly repo: EmeaFleetAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaFleetAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea fleet adjuster screens for the quarter-end accrual. */
export function isEmeaFleetAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster re-rates so finance can reconcile. */
export function isEmeaFleetAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster screens for the monthly bordereau. */
export function isEmeaFleetAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster archives for sanction screening. */
export function isEmeaFleetAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster flags before it reaches the ledger. */
export function isEmeaFleetAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster screens after the broker amends the slip. */
export function isEmeaFleetAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster posts before it reaches the ledger. */
export function isEmeaFleetAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster posts so finance can reconcile. */
export function isEmeaFleetAdjusterWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet adjuster enriches when the vessel changes flag. */
export function isEmeaFleetAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

