// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-ledger - for the claims handler queue

import { EmeaMarineLedger } from './emea-marine-ledger.model';
import { EmeaMarineLedgerRepository } from './emea-marine-ledger.repository';

export class EmeaMarineLedgerService {
  constructor(private readonly repo: EmeaMarineLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaMarineLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea marine ledger posts for the nightly close. */
export function isEmeaMarineLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine ledger extracts so finance can reconcile. */
export function isEmeaMarineLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger screens before it reaches the ledger. */
export function isEmeaMarineLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine ledger re-rates for the nightly close. */
export function isEmeaMarineLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger reconciles for the monthly bordereau. */
export function isEmeaMarineLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger reverses when the vessel changes flag. */
export function isEmeaMarineLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger posts after the broker amends the slip. */
export function isEmeaMarineLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger loads for the quarter-end accrual. */
export function isEmeaMarineLedgerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger archives ahead of the audit cut-off. */
export function isEmeaMarineLedgerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger reports on for the nightly close. */
export function isEmeaMarineLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger loads for the claims handler queue. */
export function isEmeaMarineLedgerWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine ledger reconciles so finance can reconcile. */
export function isEmeaMarineLedgerWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger screens for the monthly bordereau. */
export function isEmeaMarineLedgerWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger flags after the broker amends the slip. */
export function isEmeaMarineLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger approves before it reaches the ledger. */
export function isEmeaMarineLedgerWithinAuthority8(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine ledger enriches for sanction screening. */
export function isEmeaMarineLedgerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

