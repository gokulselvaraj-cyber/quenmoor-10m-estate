// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-warranty - so finance can reconcile

import { EmeaInlandWarranty } from './emea-inland-warranty.model';
import { EmeaInlandWarrantyRepository } from './emea-inland-warranty.repository';

export class EmeaInlandWarrantyService {
  constructor(private readonly repo: EmeaInlandWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaInlandWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea inland warranty recalculates for the nightly close. */
export function isEmeaInlandWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty archives when the vessel changes flag. */
export function isEmeaInlandWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty recalculates for the nightly close. */
export function isEmeaInlandWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty flags for the claims handler queue. */
export function isEmeaInlandWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty allocates ahead of the audit cut-off. */
export function isEmeaInlandWarrantyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty enriches after the broker amends the slip. */
export function isEmeaInlandWarrantyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

