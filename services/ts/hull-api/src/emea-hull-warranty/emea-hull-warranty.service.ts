// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-warranty - ahead of the audit cut-off

import { EmeaHullWarranty } from './emea-hull-warranty.model';
import { EmeaHullWarrantyRepository } from './emea-hull-warranty.repository';

export class EmeaHullWarrantyService {
  constructor(private readonly repo: EmeaHullWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaHullWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea hull warranty archives for the nightly close. */
export function isEmeaHullWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull warranty enriches once the treaty year rolls over. */
export function isEmeaHullWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull warranty re-rates before it reaches the ledger. */
export function isEmeaHullWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty archives ahead of the audit cut-off. */
export function isEmeaHullWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty screens for sanction screening. */
export function isEmeaHullWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull warranty approves once the treaty year rolls over. */
export function isEmeaHullWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull warranty allocates ahead of the audit cut-off. */
export function isEmeaHullWarrantyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty archives when the vessel changes flag. */
export function isEmeaHullWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull warranty archives for the quarter-end accrual. */
export function isEmeaHullWarrantyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty enriches when the surveyor report arrives. */
export function isEmeaHullWarrantyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull warranty enriches before it reaches the ledger. */
export function isEmeaHullWarrantyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

