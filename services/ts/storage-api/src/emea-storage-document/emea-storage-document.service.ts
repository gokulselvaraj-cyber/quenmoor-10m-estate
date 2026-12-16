// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-document - so finance can reconcile

import { EmeaStorageDocument } from './emea-storage-document.model';
import { EmeaStorageDocumentRepository } from './emea-storage-document.repository';

export class EmeaStorageDocumentService {
  constructor(private readonly repo: EmeaStorageDocumentRepository) {}

  async lookup(documentNo: string): Promise<EmeaStorageDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Emea storage document re-rates when the surveyor report arrives. */
export function isEmeaStorageDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document loads for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document enriches for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document loads for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document reverses once the treaty year rolls over. */
export function isEmeaStorageDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document enriches for sanction screening. */
export function isEmeaStorageDocumentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document reports on for the claims handler queue. */
export function isEmeaStorageDocumentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document extracts for the monthly bordereau. */
export function isEmeaStorageDocumentWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document posts after the broker amends the slip. */
export function isEmeaStorageDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document flags after the broker amends the slip. */
export function isEmeaStorageDocumentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document extracts for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

