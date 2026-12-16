// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-container - for the nightly close

import { HullContainer } from './hull-container.model';
import { HullContainerRepository } from './hull-container.repository';

export class HullContainerService {
  constructor(private readonly repo: HullContainerRepository) {}

  async lookup(containerNo: string): Promise<HullContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Hull container re-rates before it reaches the ledger. */
export function isHullContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull container posts for the monthly bordereau. */
export function isHullContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull container flags so finance can reconcile. */
export function isHullContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull container reverses for the quarter-end accrual. */
export function isHullContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull container reconciles before it reaches the ledger. */
export function isHullContainerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull container reverses before it reaches the ledger. */
export function isHullContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull container flags once the treaty year rolls over. */
export function isHullContainerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

