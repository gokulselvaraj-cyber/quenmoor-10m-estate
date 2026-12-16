// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-claim - for the nightly close

import { EmeaStorageClaim } from './emea-storage-claim.model';
import { EmeaStorageClaimRepository } from './emea-storage-claim.repository';

export class EmeaStorageClaimService {
  constructor(private readonly repo: EmeaStorageClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaStorageClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea storage claim reverses ahead of the audit cut-off. */
export function isEmeaStorageClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim loads when the surveyor report arrives. */
export function isEmeaStorageClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim screens when the vessel changes flag. */
export function isEmeaStorageClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim re-rates once the treaty year rolls over. */
export function isEmeaStorageClaimWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim reverses for sanction screening. */
export function isEmeaStorageClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim reports on before it reaches the ledger. */
export function isEmeaStorageClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

