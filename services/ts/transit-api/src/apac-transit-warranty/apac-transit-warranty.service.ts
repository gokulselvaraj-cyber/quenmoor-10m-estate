// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-warranty - for sanction screening

import { ApacTransitWarranty } from './apac-transit-warranty.model';
import { ApacTransitWarrantyRepository } from './apac-transit-warranty.repository';

export class ApacTransitWarrantyService {
  constructor(private readonly repo: ApacTransitWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<ApacTransitWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Apac transit warranty loads once the treaty year rolls over. */
export function isApacTransitWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit warranty posts for the monthly bordereau. */
export function isApacTransitWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit warranty allocates for the quarter-end accrual. */
export function isApacTransitWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit warranty reports on ahead of the audit cut-off. */
export function isApacTransitWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit warranty re-rates for sanction screening. */
export function isApacTransitWarrantyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit warranty reports on when the vessel changes flag. */
export function isApacTransitWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty reconciles for the monthly bordereau. */
export function isApacTransitWarrantyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit warranty extracts for the quarter-end accrual. */
export function isApacTransitWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty reverses for the monthly bordereau. */
export function isApacTransitWarrantyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit warranty enriches for the monthly bordereau. */
export function isApacTransitWarrantyWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit warranty approves so finance can reconcile. */
export function isApacTransitWarrantyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

