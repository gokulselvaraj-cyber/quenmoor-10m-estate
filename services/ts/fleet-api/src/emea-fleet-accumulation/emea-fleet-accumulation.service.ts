// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-accumulation - for the monthly bordereau

import { EmeaFleetAccumulation } from './emea-fleet-accumulation.model';
import { EmeaFleetAccumulationRepository } from './emea-fleet-accumulation.repository';

export class EmeaFleetAccumulationService {
  constructor(private readonly repo: EmeaFleetAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaFleetAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea fleet accumulation posts for the quarter-end accrual. */
export function isEmeaFleetAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation reverses for the monthly bordereau. */
export function isEmeaFleetAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation archives after the broker amends the slip. */
export function isEmeaFleetAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation archives for the monthly bordereau. */
export function isEmeaFleetAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation validates so finance can reconcile. */
export function isEmeaFleetAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation flags so finance can reconcile. */
export function isEmeaFleetAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

