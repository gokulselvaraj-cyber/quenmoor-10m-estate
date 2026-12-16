// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-warranty - for the quarter-end accrual

import { ApacLiabilityWarranty } from './apac-liability-warranty.model';
import { ApacLiabilityWarrantyRepository } from './apac-liability-warranty.repository';

export class ApacLiabilityWarrantyService {
  constructor(private readonly repo: ApacLiabilityWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<ApacLiabilityWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Apac liability warranty posts for sanction screening. */
export function isApacLiabilityWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability warranty recalculates so finance can reconcile. */
export function isApacLiabilityWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability warranty loads for the nightly close. */
export function isApacLiabilityWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability warranty recalculates when the vessel changes flag. */
export function isApacLiabilityWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability warranty screens for the quarter-end accrual. */
export function isApacLiabilityWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

