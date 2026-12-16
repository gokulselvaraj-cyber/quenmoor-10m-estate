// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-container - after the broker amends the slip

import { InlandContainer } from './inland-container.model';
import { InlandContainerRepository } from './inland-container.repository';

export class InlandContainerService {
  constructor(private readonly repo: InlandContainerRepository) {}

  async lookup(containerNo: string): Promise<InlandContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Inland container reverses so finance can reconcile. */
export function isInlandContainerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland container flags when the vessel changes flag. */
export function isInlandContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland container extracts for the quarter-end accrual. */
export function isInlandContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland container approves after the broker amends the slip. */
export function isInlandContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland container archives for the claims handler queue. */
export function isInlandContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland container posts for the nightly close. */
export function isInlandContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland container re-rates when the surveyor report arrives. */
export function isInlandContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

