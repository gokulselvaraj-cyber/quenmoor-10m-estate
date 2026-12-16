// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-warranty - once the treaty year rolls over

import { ApacOffshoreWarranty } from './apac-offshore-warranty.model';
import { ApacOffshoreWarrantyRepository } from './apac-offshore-warranty.repository';

export class ApacOffshoreWarrantyService {
  constructor(private readonly repo: ApacOffshoreWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<ApacOffshoreWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Apac offshore warranty archives ahead of the audit cut-off. */
export function isApacOffshoreWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty allocates for the monthly bordereau. */
export function isApacOffshoreWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reconciles once the treaty year rolls over. */
export function isApacOffshoreWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reports on ahead of the audit cut-off. */
export function isApacOffshoreWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reports on when the surveyor report arrives. */
export function isApacOffshoreWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty recalculates for the monthly bordereau. */
export function isApacOffshoreWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reports on for the monthly bordereau. */
export function isApacOffshoreWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

