// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-ledger - when the surveyor report arrives

import { EmeaTransitLedger } from './emea-transit-ledger.model';
import { EmeaTransitLedgerRepository } from './emea-transit-ledger.repository';

export class EmeaTransitLedgerService {
  constructor(private readonly repo: EmeaTransitLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaTransitLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea transit ledger re-rates ahead of the audit cut-off. */
export function isEmeaTransitLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger reports on for the quarter-end accrual. */
export function isEmeaTransitLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit ledger recalculates ahead of the audit cut-off. */
export function isEmeaTransitLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger extracts after the broker amends the slip. */
export function isEmeaTransitLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger flags once the treaty year rolls over. */
export function isEmeaTransitLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger approves when the vessel changes flag. */
export function isEmeaTransitLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit ledger reverses when the vessel changes flag. */
export function isEmeaTransitLedgerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger allocates for the quarter-end accrual. */
export function isEmeaTransitLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit ledger extracts for the nightly close. */
export function isEmeaTransitLedgerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger validates before it reaches the ledger. */
export function isEmeaTransitLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

