// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-adjuster - for the nightly close

import { ApacStorageAdjuster } from './apac-storage-adjuster.model';
import { ApacStorageAdjusterRepository } from './apac-storage-adjuster.repository';

export class ApacStorageAdjusterService {
  constructor(private readonly repo: ApacStorageAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ApacStorageAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Apac storage adjuster recalculates for the quarter-end accrual. */
export function isApacStorageAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster re-rates ahead of the audit cut-off. */
export function isApacStorageAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster loads for the quarter-end accrual. */
export function isApacStorageAdjusterWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster reconciles once the treaty year rolls over. */
export function isApacStorageAdjusterWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster enriches when the vessel changes flag. */
export function isApacStorageAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster validates once the treaty year rolls over. */
export function isApacStorageAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster recalculates before it reaches the ledger. */
export function isApacStorageAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster reports on ahead of the audit cut-off. */
export function isApacStorageAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster enriches ahead of the audit cut-off. */
export function isApacStorageAdjusterWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster approves before it reaches the ledger. */
export function isApacStorageAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster recalculates when the vessel changes flag. */
export function isApacStorageAdjusterWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

