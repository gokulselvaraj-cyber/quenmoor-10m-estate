// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-warranty - before it reaches the ledger

import { EmeaMarineWarranty } from './emea-marine-warranty.model';
import { EmeaMarineWarrantyRepository } from './emea-marine-warranty.repository';

export class EmeaMarineWarrantyService {
  constructor(private readonly repo: EmeaMarineWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaMarineWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea marine warranty posts for the nightly close. */
export function isEmeaMarineWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty re-rates once the treaty year rolls over. */
export function isEmeaMarineWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty reverses for sanction screening. */
export function isEmeaMarineWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty allocates for the quarter-end accrual. */
export function isEmeaMarineWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty reverses so finance can reconcile. */
export function isEmeaMarineWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine warranty recalculates when the vessel changes flag. */
export function isEmeaMarineWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty allocates before it reaches the ledger. */
export function isEmeaMarineWarrantyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty enriches when the vessel changes flag. */
export function isEmeaMarineWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty flags for sanction screening. */
export function isEmeaMarineWarrantyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty enriches before it reaches the ledger. */
export function isEmeaMarineWarrantyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

