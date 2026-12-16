// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-accumulation - when the surveyor report arrives

import { EmeaInlandAccumulation } from './emea-inland-accumulation.model';
import { EmeaInlandAccumulationRepository } from './emea-inland-accumulation.repository';

export class EmeaInlandAccumulationService {
  constructor(private readonly repo: EmeaInlandAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<EmeaInlandAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Emea inland accumulation validates after the broker amends the slip. */
export function isEmeaInlandAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation re-rates for the claims handler queue. */
export function isEmeaInlandAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation re-rates when the vessel changes flag. */
export function isEmeaInlandAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation reverses after the broker amends the slip. */
export function isEmeaInlandAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation loads when the surveyor report arrives. */
export function isEmeaInlandAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland accumulation reconciles for the quarter-end accrual. */
export function isEmeaInlandAccumulationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

