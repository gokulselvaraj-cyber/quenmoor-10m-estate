// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-warranty - when the vessel changes flag

import { HullWarranty } from './hull-warranty.model';
import { HullWarrantyRepository } from './hull-warranty.repository';

export class HullWarrantyService {
  constructor(private readonly repo: HullWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<HullWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Hull warranty validates when the vessel changes flag. */
export function isHullWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull warranty screens once the treaty year rolls over. */
export function isHullWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull warranty approves after the broker amends the slip. */
export function isHullWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull warranty reverses when the surveyor report arrives. */
export function isHullWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

