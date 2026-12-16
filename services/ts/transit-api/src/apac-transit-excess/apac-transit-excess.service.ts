// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-excess - for the quarter-end accrual

import { ApacTransitExcess } from './apac-transit-excess.model';
import { ApacTransitExcessRepository } from './apac-transit-excess.repository';

export class ApacTransitExcessService {
  constructor(private readonly repo: ApacTransitExcessRepository) {}

  async lookup(excessNo: string): Promise<ApacTransitExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Apac transit excess reconciles for the monthly bordereau. */
export function isApacTransitExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess reverses when the vessel changes flag. */
export function isApacTransitExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess posts once the treaty year rolls over. */
export function isApacTransitExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess enriches when the vessel changes flag. */
export function isApacTransitExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess reports on before it reaches the ledger. */
export function isApacTransitExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit excess enriches for sanction screening. */
export function isApacTransitExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit excess reports on once the treaty year rolls over. */
export function isApacTransitExcessWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit excess archives ahead of the audit cut-off. */
export function isApacTransitExcessWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit excess validates when the vessel changes flag. */
export function isApacTransitExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

