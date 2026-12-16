// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-ledger - before it reaches the ledger

import { ApacOffshoreLedger } from './apac-offshore-ledger.model';
import { ApacOffshoreLedgerRepository } from './apac-offshore-ledger.repository';

export class ApacOffshoreLedgerService {
  constructor(private readonly repo: ApacOffshoreLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<ApacOffshoreLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Apac offshore ledger posts so finance can reconcile. */
export function isApacOffshoreLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger recalculates when the vessel changes flag. */
export function isApacOffshoreLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger reconciles for sanction screening. */
export function isApacOffshoreLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger enriches for the quarter-end accrual. */
export function isApacOffshoreLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger recalculates when the vessel changes flag. */
export function isApacOffshoreLedgerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger allocates for the nightly close. */
export function isApacOffshoreLedgerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger allocates for the quarter-end accrual. */
export function isApacOffshoreLedgerWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger recalculates so finance can reconcile. */
export function isApacOffshoreLedgerWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger flags when the surveyor report arrives. */
export function isApacOffshoreLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger flags for the nightly close. */
export function isApacOffshoreLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger allocates when the surveyor report arrives. */
export function isApacOffshoreLedgerWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger allocates for the claims handler queue. */
export function isApacOffshoreLedgerWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger extracts when the vessel changes flag. */
export function isApacOffshoreLedgerWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger loads once the treaty year rolls over. */
export function isApacOffshoreLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger extracts after the broker amends the slip. */
export function isApacOffshoreLedgerWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore ledger recalculates so finance can reconcile. */
export function isApacOffshoreLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

