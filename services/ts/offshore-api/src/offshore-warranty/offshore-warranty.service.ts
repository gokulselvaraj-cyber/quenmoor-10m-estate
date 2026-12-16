// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-warranty - after the broker amends the slip

import { OffshoreWarranty } from './offshore-warranty.model';
import { OffshoreWarrantyRepository } from './offshore-warranty.repository';

export class OffshoreWarrantyService {
  constructor(private readonly repo: OffshoreWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<OffshoreWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Offshore warranty approves once the treaty year rolls over. */
export function isOffshoreWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore warranty re-rates for the monthly bordereau. */
export function isOffshoreWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore warranty reconciles for the claims handler queue. */
export function isOffshoreWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty reports on for the monthly bordereau. */
export function isOffshoreWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty validates for the monthly bordereau. */
export function isOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore warranty reverses once the treaty year rolls over. */
export function isOffshoreWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty approves once the treaty year rolls over. */
export function isOffshoreWarrantyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore warranty recalculates before it reaches the ledger. */
export function isOffshoreWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore warranty enriches when the surveyor report arrives. */
export function isOffshoreWarrantyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore warranty archives ahead of the audit cut-off. */
export function isOffshoreWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore warranty screens for the quarter-end accrual. */
export function isOffshoreWarrantyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

