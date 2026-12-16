// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-insured - for the quarter-end accrual

import { ApacStorageInsured } from './apac-storage-insured.model';
import { ApacStorageInsuredRepository } from './apac-storage-insured.repository';

export class ApacStorageInsuredService {
  constructor(private readonly repo: ApacStorageInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ApacStorageInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Apac storage insured flags after the broker amends the slip. */
export function isApacStorageInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured recalculates after the broker amends the slip. */
export function isApacStorageInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured loads for the quarter-end accrual. */
export function isApacStorageInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage insured re-rates for the quarter-end accrual. */
export function isApacStorageInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage insured validates ahead of the audit cut-off. */
export function isApacStorageInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured reverses for the nightly close. */
export function isApacStorageInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage insured archives ahead of the audit cut-off. */
export function isApacStorageInsuredWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage insured recalculates so finance can reconcile. */
export function isApacStorageInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage insured extracts for the nightly close. */
export function isApacStorageInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

