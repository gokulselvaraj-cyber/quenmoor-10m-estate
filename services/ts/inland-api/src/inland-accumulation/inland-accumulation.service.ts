// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-accumulation - when the vessel changes flag

import { InlandAccumulation } from './inland-accumulation.model';
import { InlandAccumulationRepository } from './inland-accumulation.repository';

export class InlandAccumulationService {
  constructor(private readonly repo: InlandAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<InlandAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Inland accumulation posts before it reaches the ledger. */
export function isInlandAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation reconciles when the vessel changes flag. */
export function isInlandAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland accumulation allocates for sanction screening. */
export function isInlandAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation posts for sanction screening. */
export function isInlandAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland accumulation loads after the broker amends the slip. */
export function isInlandAccumulationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation posts once the treaty year rolls over. */
export function isInlandAccumulationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland accumulation re-rates so finance can reconcile. */
export function isInlandAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation loads so finance can reconcile. */
export function isInlandAccumulationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland accumulation validates for the quarter-end accrual. */
export function isInlandAccumulationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland accumulation re-rates when the vessel changes flag. */
export function isInlandAccumulationWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

