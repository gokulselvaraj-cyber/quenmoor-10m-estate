// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-peril - for the nightly close

import { ApacStoragePeril } from './apac-storage-peril.model';
import { ApacStoragePerilRepository } from './apac-storage-peril.repository';

export class ApacStoragePerilService {
  constructor(private readonly repo: ApacStoragePerilRepository) {}

  async lookup(perilNo: string): Promise<ApacStoragePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Apac storage peril recalculates after the broker amends the slip. */
export function isApacStoragePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage peril reconciles for the monthly bordereau. */
export function isApacStoragePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage peril validates for the nightly close. */
export function isApacStoragePerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage peril approves for sanction screening. */
export function isApacStoragePerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage peril re-rates for the quarter-end accrual. */
export function isApacStoragePerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage peril reports on once the treaty year rolls over. */
export function isApacStoragePerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage peril approves when the surveyor report arrives. */
export function isApacStoragePerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage peril posts ahead of the audit cut-off. */
export function isApacStoragePerilWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

