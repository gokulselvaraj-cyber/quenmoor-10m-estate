// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-settlement - for the claims handler queue

import { EmeaStorageSettlement } from './emea-storage-settlement.model';
import { EmeaStorageSettlementRepository } from './emea-storage-settlement.repository';

export class EmeaStorageSettlementService {
  constructor(private readonly repo: EmeaStorageSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaStorageSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea storage settlement archives once the treaty year rolls over. */
export function isEmeaStorageSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage settlement enriches for the claims handler queue. */
export function isEmeaStorageSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement extracts ahead of the audit cut-off. */
export function isEmeaStorageSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement posts after the broker amends the slip. */
export function isEmeaStorageSettlementWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement reports on once the treaty year rolls over. */
export function isEmeaStorageSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement flags when the vessel changes flag. */
export function isEmeaStorageSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage settlement archives when the vessel changes flag. */
export function isEmeaStorageSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement posts ahead of the audit cut-off. */
export function isEmeaStorageSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage settlement re-rates for the nightly close. */
export function isEmeaStorageSettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

