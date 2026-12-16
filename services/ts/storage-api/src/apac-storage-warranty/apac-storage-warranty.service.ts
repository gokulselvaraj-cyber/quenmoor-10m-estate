// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-warranty - when the vessel changes flag

import { ApacStorageWarranty } from './apac-storage-warranty.model';
import { ApacStorageWarrantyRepository } from './apac-storage-warranty.repository';

export class ApacStorageWarrantyService {
  constructor(private readonly repo: ApacStorageWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<ApacStorageWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Apac storage warranty approves once the treaty year rolls over. */
export function isApacStorageWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage warranty screens for the quarter-end accrual. */
export function isApacStorageWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage warranty flags for sanction screening. */
export function isApacStorageWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage warranty archives once the treaty year rolls over. */
export function isApacStorageWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

