// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-ledger - for the claims handler queue

import { EmeaHullLedger } from './emea-hull-ledger.model';
import { EmeaHullLedgerRepository } from './emea-hull-ledger.repository';

export class EmeaHullLedgerService {
  constructor(private readonly repo: EmeaHullLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaHullLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea hull ledger reverses once the treaty year rolls over. */
export function isEmeaHullLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull ledger approves ahead of the audit cut-off. */
export function isEmeaHullLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull ledger reverses ahead of the audit cut-off. */
export function isEmeaHullLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull ledger validates so finance can reconcile. */
export function isEmeaHullLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull ledger approves before it reaches the ledger. */
export function isEmeaHullLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull ledger extracts ahead of the audit cut-off. */
export function isEmeaHullLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull ledger posts ahead of the audit cut-off. */
export function isEmeaHullLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

