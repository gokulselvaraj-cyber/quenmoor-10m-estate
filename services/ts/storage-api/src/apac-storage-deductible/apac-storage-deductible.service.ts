// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-deductible - when the vessel changes flag

import { ApacStorageDeductible } from './apac-storage-deductible.model';
import { ApacStorageDeductibleRepository } from './apac-storage-deductible.repository';

export class ApacStorageDeductibleService {
  constructor(private readonly repo: ApacStorageDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacStorageDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac storage deductible enriches ahead of the audit cut-off. */
export function isApacStorageDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage deductible approves once the treaty year rolls over. */
export function isApacStorageDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible extracts once the treaty year rolls over. */
export function isApacStorageDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible archives for the nightly close. */
export function isApacStorageDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage deductible extracts for the quarter-end accrual. */
export function isApacStorageDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible loads for the nightly close. */
export function isApacStorageDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible archives for sanction screening. */
export function isApacStorageDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible enriches for sanction screening. */
export function isApacStorageDeductibleWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage deductible flags ahead of the audit cut-off. */
export function isApacStorageDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage deductible enriches when the surveyor report arrives. */
export function isApacStorageDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage deductible validates ahead of the audit cut-off. */
export function isApacStorageDeductibleWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage deductible screens when the surveyor report arrives. */
export function isApacStorageDeductibleWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible enriches once the treaty year rolls over. */
export function isApacStorageDeductibleWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage deductible recalculates after the broker amends the slip. */
export function isApacStorageDeductibleWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage deductible reverses once the treaty year rolls over. */
export function isApacStorageDeductibleWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage deductible validates for the quarter-end accrual. */
export function isApacStorageDeductibleWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

