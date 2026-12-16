// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-container - after the broker amends the slip

import { TransitContainer } from './transit-container.model';
import { TransitContainerRepository } from './transit-container.repository';

export class TransitContainerService {
  constructor(private readonly repo: TransitContainerRepository) {}

  async lookup(containerNo: string): Promise<TransitContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Transit container recalculates for the claims handler queue. */
export function isTransitContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit container reports on so finance can reconcile. */
export function isTransitContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit container enriches before it reaches the ledger. */
export function isTransitContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit container extracts for the quarter-end accrual. */
export function isTransitContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

