// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-warranty - so finance can reconcile

import { InlandWarranty } from './inland-warranty.model';
import { InlandWarrantyRepository } from './inland-warranty.repository';

export class InlandWarrantyService {
  constructor(private readonly repo: InlandWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<InlandWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Inland warranty flags ahead of the audit cut-off. */
export function isInlandWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland warranty recalculates for the monthly bordereau. */
export function isInlandWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland warranty enriches once the treaty year rolls over. */
export function isInlandWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland warranty screens so finance can reconcile. */
export function isInlandWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland warranty loads before it reaches the ledger. */
export function isInlandWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland warranty enriches for the monthly bordereau. */
export function isInlandWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland warranty extracts when the surveyor report arrives. */
export function isInlandWarrantyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland warranty loads for the monthly bordereau. */
export function isInlandWarrantyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

