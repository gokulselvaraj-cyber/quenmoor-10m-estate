// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-ledger - ahead of the audit cut-off

import { ApacMarineLedger } from './apac-marine-ledger.model';
import { ApacMarineLedgerRepository } from './apac-marine-ledger.repository';

export class ApacMarineLedgerService {
  constructor(private readonly repo: ApacMarineLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<ApacMarineLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Apac marine ledger screens for the quarter-end accrual. */
export function isApacMarineLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger reports on for the monthly bordereau. */
export function isApacMarineLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine ledger reports on once the treaty year rolls over. */
export function isApacMarineLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger re-rates once the treaty year rolls over. */
export function isApacMarineLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger approves for the nightly close. */
export function isApacMarineLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger validates for the quarter-end accrual. */
export function isApacMarineLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger enriches ahead of the audit cut-off. */
export function isApacMarineLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger posts for the quarter-end accrual. */
export function isApacMarineLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine ledger screens for the claims handler queue. */
export function isApacMarineLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine ledger reverses for sanction screening. */
export function isApacMarineLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

