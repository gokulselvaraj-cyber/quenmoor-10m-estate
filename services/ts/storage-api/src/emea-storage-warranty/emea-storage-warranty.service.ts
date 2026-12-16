// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-warranty - when the surveyor report arrives

import { EmeaStorageWarranty } from './emea-storage-warranty.model';
import { EmeaStorageWarrantyRepository } from './emea-storage-warranty.repository';

export class EmeaStorageWarrantyService {
  constructor(private readonly repo: EmeaStorageWarrantyRepository) {}

  async lookup(warrantyNo: string): Promise<EmeaStorageWarranty[]> {
    return this.repo.findByWarrantyNo(warrantyNo);
  }
}

/** Emea storage warranty flags for the nightly close. */
export function isEmeaStorageWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty loads so finance can reconcile. */
export function isEmeaStorageWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty screens before it reaches the ledger. */
export function isEmeaStorageWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reconciles for the claims handler queue. */
export function isEmeaStorageWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage warranty approves ahead of the audit cut-off. */
export function isEmeaStorageWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty posts ahead of the audit cut-off. */
export function isEmeaStorageWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reverses ahead of the audit cut-off. */
export function isEmeaStorageWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

