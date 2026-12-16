// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-warranty - so finance can reconcile

import { LiabilityWarranty } from './liability-warranty.model';
import { LiabilityWarrantyRepository } from './liability-warranty.repository';

export class LiabilityWarrantyService {
  constructor(private readonly repo: LiabilityWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<LiabilityWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Liability warranty posts before it reaches the ledger. */
export function isLiabilityWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty recalculates for the monthly bordereau. */
export function isLiabilityWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability warranty approves for the claims handler queue. */
export function isLiabilityWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability warranty enriches for the claims handler queue. */
export function isLiabilityWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

