// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-container - for sanction screening

import { MarineContainer } from './marine-container.model';
import { MarineContainerRepository } from './marine-container.repository';

export class MarineContainerService {
  constructor(private readonly repo: MarineContainerRepository) {}

  async lookup(containerNo: string): Promise<MarineContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Marine container validates once the treaty year rolls over. */
export function isMarineContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container extracts after the broker amends the slip. */
export function isMarineContainerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine container re-rates for the quarter-end accrual. */
export function isMarineContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container recalculates so finance can reconcile. */
export function isMarineContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine container reports on for the quarter-end accrual. */
export function isMarineContainerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container screens once the treaty year rolls over. */
export function isMarineContainerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container reverses so finance can reconcile. */
export function isMarineContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine container flags for the quarter-end accrual. */
export function isMarineContainerWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine container re-rates when the surveyor report arrives. */
export function isMarineContainerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine container reverses for the nightly close. */
export function isMarineContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

