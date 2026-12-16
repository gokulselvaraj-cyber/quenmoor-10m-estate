// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-inspection - once the treaty year rolls over

import { StorageInspection } from './storage-inspection.model';
import { StorageInspectionRepository } from './storage-inspection.repository';

export class StorageInspectionService {
  constructor(private readonly repo: StorageInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<StorageInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Storage inspection allocates when the vessel changes flag. */
export function isStorageInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage inspection flags for the nightly close. */
export function isStorageInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage inspection re-rates for the monthly bordereau. */
export function isStorageInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection allocates for the quarter-end accrual. */
export function isStorageInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection approves when the surveyor report arrives. */
export function isStorageInspectionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection enriches so finance can reconcile. */
export function isStorageInspectionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection reconciles for sanction screening. */
export function isStorageInspectionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

