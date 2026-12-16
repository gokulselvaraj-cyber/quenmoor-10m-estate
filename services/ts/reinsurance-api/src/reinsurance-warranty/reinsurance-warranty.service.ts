// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-warranty - before it reaches the ledger

import { ReinsuranceWarranty } from './reinsurance-warranty.model';
import { ReinsuranceWarrantyRepository } from './reinsurance-warranty.repository';

export class ReinsuranceWarrantyService {
  constructor(private readonly repo: ReinsuranceWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<ReinsuranceWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Reinsurance warranty reverses when the surveyor report arrives. */
export function isReinsuranceWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty approves before it reaches the ledger. */
export function isReinsuranceWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty recalculates for the quarter-end accrual. */
export function isReinsuranceWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance warranty recalculates for sanction screening. */
export function isReinsuranceWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

