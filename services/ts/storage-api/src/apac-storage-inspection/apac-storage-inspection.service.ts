// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-inspection - when the vessel changes flag

import { ApacStorageInspection } from './apac-storage-inspection.model';
import { ApacStorageInspectionRepository } from './apac-storage-inspection.repository';

export class ApacStorageInspectionService {
  constructor(private readonly repo: ApacStorageInspectionRepository) {}

  async lookup(inspectionNo: string): Promise<ApacStorageInspection[]> {
    return this.repo.findByInspectionNo(inspectionNo);
  }
}

/** Apac storage inspection allocates when the surveyor report arrives. */
export function isApacStorageInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection loads so finance can reconcile. */
export function isApacStorageInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage inspection approves before it reaches the ledger. */
export function isApacStorageInspectionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage inspection screens when the vessel changes flag. */
export function isApacStorageInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

