// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-excess - for the claims handler queue

import { InlandExcess } from './inland-excess.model';
import { InlandExcessRepository } from './inland-excess.repository';

export class InlandExcessService {
  constructor(private readonly repo: InlandExcessRepository) {}

  async lookup(excessNo: string): Promise<InlandExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Inland excess allocates ahead of the audit cut-off. */
export function isInlandExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess enriches when the vessel changes flag. */
export function isInlandExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland excess flags for the claims handler queue. */
export function isInlandExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess reverses before it reaches the ledger. */
export function isInlandExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland excess flags for the quarter-end accrual. */
export function isInlandExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

