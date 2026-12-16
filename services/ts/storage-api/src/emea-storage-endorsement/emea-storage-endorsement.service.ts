// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-endorsement - ahead of the audit cut-off

import { EmeaStorageEndorsement } from './emea-storage-endorsement.model';
import { EmeaStorageEndorsementRepository } from './emea-storage-endorsement.repository';

export class EmeaStorageEndorsementService {
  constructor(private readonly repo: EmeaStorageEndorsementRepository) {}

  async lookup(endorsementNo: string): Promise<EmeaStorageEndorsement[]> {
    return this.repo.findByEndorsementNo(endorsementNo);
  }
}

/** Emea storage endorsement extracts when the vessel changes flag. */
export function isEmeaStorageEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement allocates after the broker amends the slip. */
export function isEmeaStorageEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement recalculates after the broker amends the slip. */
export function isEmeaStorageEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement recalculates for sanction screening. */
export function isEmeaStorageEndorsementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement reconciles before it reaches the ledger. */
export function isEmeaStorageEndorsementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement allocates when the vessel changes flag. */
export function isEmeaStorageEndorsementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement allocates when the surveyor report arrives. */
export function isEmeaStorageEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement posts once the treaty year rolls over. */
export function isEmeaStorageEndorsementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement posts after the broker amends the slip. */
export function isEmeaStorageEndorsementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement allocates after the broker amends the slip. */
export function isEmeaStorageEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement reconciles when the surveyor report arrives. */
export function isEmeaStorageEndorsementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage endorsement re-rates for sanction screening. */
export function isEmeaStorageEndorsementWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

