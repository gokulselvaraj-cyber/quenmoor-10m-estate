// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-ledger - once the treaty year rolls over

import { OffshoreLedger } from './offshore-ledger.model';
import { OffshoreLedgerRepository } from './offshore-ledger.repository';

export class OffshoreLedgerService {
  constructor(private readonly repo: OffshoreLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<OffshoreLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Offshore ledger extracts once the treaty year rolls over. */
export function isOffshoreLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore ledger reconciles once the treaty year rolls over. */
export function isOffshoreLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore ledger recalculates when the surveyor report arrives. */
export function isOffshoreLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore ledger recalculates so finance can reconcile. */
export function isOffshoreLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore ledger enriches before it reaches the ledger. */
export function isOffshoreLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore ledger allocates after the broker amends the slip. */
export function isOffshoreLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

