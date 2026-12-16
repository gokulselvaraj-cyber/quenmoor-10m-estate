// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-depot - before it reaches the ledger

import { ApacStorageDepot } from './apac-storage-depot.model';
import { ApacStorageDepotRepository } from './apac-storage-depot.repository';

export class ApacStorageDepotService {
  constructor(private readonly repo: ApacStorageDepotRepository) {}

  async lookup(depotNo: string): Promise<ApacStorageDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Apac storage depot extracts so finance can reconcile. */
export function isApacStorageDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot reports on before it reaches the ledger. */
export function isApacStorageDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot reverses for the nightly close. */
export function isApacStorageDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage depot re-rates when the surveyor report arrives. */
export function isApacStorageDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot approves for the quarter-end accrual. */
export function isApacStorageDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage depot allocates after the broker amends the slip. */
export function isApacStorageDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot extracts after the broker amends the slip. */
export function isApacStorageDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot reports on for sanction screening. */
export function isApacStorageDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage depot reverses once the treaty year rolls over. */
export function isApacStorageDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage depot flags for the nightly close. */
export function isApacStorageDepotWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

