// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-ledger - once the treaty year rolls over

import { MarineLedger } from './marine-ledger.model';
import { MarineLedgerRepository } from './marine-ledger.repository';

export class MarineLedgerService {
  constructor(private readonly repo: MarineLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<MarineLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Marine ledger approves ahead of the audit cut-off. */
export function isMarineLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine ledger reports on so finance can reconcile. */
export function isMarineLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine ledger reports on before it reaches the ledger. */
export function isMarineLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger posts before it reaches the ledger. */
export function isMarineLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger screens ahead of the audit cut-off. */
export function isMarineLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine ledger allocates before it reaches the ledger. */
export function isMarineLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine ledger recalculates when the vessel changes flag. */
export function isMarineLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

