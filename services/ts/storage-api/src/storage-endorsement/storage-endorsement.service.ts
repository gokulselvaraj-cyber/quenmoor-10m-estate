// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-endorsement - when the vessel changes flag

import { StorageEndorsement } from './storage-endorsement.model';
import { StorageEndorsementRepository } from './storage-endorsement.repository';

export class StorageEndorsementService {
  constructor(private readonly repo: StorageEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<StorageEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Storage endorsement reports on before it reaches the ledger. */
export function isStorageEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement archives before it reaches the ledger. */
export function isStorageEndorsementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage endorsement posts so finance can reconcile. */
export function isStorageEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement validates before it reaches the ledger. */
export function isStorageEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage endorsement screens for the monthly bordereau. */
export function isStorageEndorsementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

