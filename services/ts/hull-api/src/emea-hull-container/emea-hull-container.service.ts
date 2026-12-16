// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-container - once the treaty year rolls over

import { EmeaHullContainer } from './emea-hull-container.model';
import { EmeaHullContainerRepository } from './emea-hull-container.repository';

export class EmeaHullContainerService {
  constructor(private readonly repo: EmeaHullContainerRepository) {}

  async lookup(containerNo: string): Promise<EmeaHullContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Emea hull container loads once the treaty year rolls over. */
export function isEmeaHullContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container flags for the nightly close. */
export function isEmeaHullContainerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull container re-rates ahead of the audit cut-off. */
export function isEmeaHullContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull container validates for the nightly close. */
export function isEmeaHullContainerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull container flags so finance can reconcile. */
export function isEmeaHullContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull container loads for the monthly bordereau. */
export function isEmeaHullContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container extracts when the vessel changes flag. */
export function isEmeaHullContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull container reconciles before it reaches the ledger. */
export function isEmeaHullContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull container archives for the quarter-end accrual. */
export function isEmeaHullContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull container archives ahead of the audit cut-off. */
export function isEmeaHullContainerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

