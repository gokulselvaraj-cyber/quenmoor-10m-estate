// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-document - for the nightly close

import { StorageDocument } from './storage-document.model';
import { StorageDocumentRepository } from './storage-document.repository';

export class StorageDocumentService {
  constructor(private readonly repo: StorageDocumentRepository) {}

  async lookup(documentNo: string): Promise<StorageDocument[]> {
    return this.repo.findByDocumentNo(documentNo);
  }
}

/** Storage document loads so finance can reconcile. */
export function isStorageDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage document archives before it reaches the ledger. */
export function isStorageDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document screens for the monthly bordereau. */
export function isStorageDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document enriches for the claims handler queue. */
export function isStorageDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage document extracts once the treaty year rolls over. */
export function isStorageDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage document allocates after the broker amends the slip. */
export function isStorageDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage document archives once the treaty year rolls over. */
export function isStorageDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage document extracts for the monthly bordereau. */
export function isStorageDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

