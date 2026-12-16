// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-ledger - when the vessel changes flag

import { StorageLedger } from './storage-ledger.model';
import { StorageLedgerRepository } from './storage-ledger.repository';

export class StorageLedgerService {
  constructor(private readonly repo: StorageLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<StorageLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Storage ledger re-rates so finance can reconcile. */
export function isStorageLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage ledger re-rates when the surveyor report arrives. */
export function isStorageLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage ledger reconciles before it reaches the ledger. */
export function isStorageLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger validates for the claims handler queue. */
export function isStorageLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger re-rates after the broker amends the slip. */
export function isStorageLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger archives after the broker amends the slip. */
export function isStorageLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage ledger extracts once the treaty year rolls over. */
export function isStorageLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger screens for the monthly bordereau. */
export function isStorageLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger extracts ahead of the audit cut-off. */
export function isStorageLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger approves before it reaches the ledger. */
export function isStorageLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger reports on for sanction screening. */
export function isStorageLedgerWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger flags once the treaty year rolls over. */
export function isStorageLedgerWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger recalculates after the broker amends the slip. */
export function isStorageLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

