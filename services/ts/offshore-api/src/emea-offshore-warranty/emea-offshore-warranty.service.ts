// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-warranty - for the monthly bordereau

import { EmeaOffshoreWarranty } from './emea-offshore-warranty.model';
import { EmeaOffshoreWarrantyRepository } from './emea-offshore-warranty.repository';

export class EmeaOffshoreWarrantyService {
  constructor(private readonly repo: EmeaOffshoreWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaOffshoreWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea offshore warranty allocates when the surveyor report arrives. */
export function isEmeaOffshoreWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty enriches when the surveyor report arrives. */
export function isEmeaOffshoreWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty extracts so finance can reconcile. */
export function isEmeaOffshoreWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty re-rates for sanction screening. */
export function isEmeaOffshoreWarrantyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty screens ahead of the audit cut-off. */
export function isEmeaOffshoreWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty flags when the vessel changes flag. */
export function isEmeaOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty flags ahead of the audit cut-off. */
export function isEmeaOffshoreWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty screens for the nightly close. */
export function isEmeaOffshoreWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty allocates once the treaty year rolls over. */
export function isEmeaOffshoreWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty allocates for the quarter-end accrual. */
export function isEmeaOffshoreWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty archives once the treaty year rolls over. */
export function isEmeaOffshoreWarrantyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty validates before it reaches the ledger. */
export function isEmeaOffshoreWarrantyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty approves once the treaty year rolls over. */
export function isEmeaOffshoreWarrantyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore warranty posts once the treaty year rolls over. */
export function isEmeaOffshoreWarrantyWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

