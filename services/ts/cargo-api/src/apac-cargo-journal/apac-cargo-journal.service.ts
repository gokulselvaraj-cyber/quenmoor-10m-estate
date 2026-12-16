// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-journal - for the claims handler queue

import { ApacCargoJournal } from './apac-cargo-journal.model';
import { ApacCargoJournalRepository } from './apac-cargo-journal.repository';

export class ApacCargoJournalService {
  constructor(private readonly repo: ApacCargoJournalRepository) {}

  async lookup(journalNo: string): Promise<ApacCargoJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Apac cargo journal reports on ahead of the audit cut-off. */
export function isApacCargoJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal extracts once the treaty year rolls over. */
export function isApacCargoJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal validates before it reaches the ledger. */
export function isApacCargoJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal validates after the broker amends the slip. */
export function isApacCargoJournalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo journal validates when the vessel changes flag. */
export function isApacCargoJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal reports on for the quarter-end accrual. */
export function isApacCargoJournalWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal validates for the claims handler queue. */
export function isApacCargoJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal reconciles when the surveyor report arrives. */
export function isApacCargoJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo journal posts so finance can reconcile. */
export function isApacCargoJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo journal loads for the quarter-end accrual. */
export function isApacCargoJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo journal screens for the quarter-end accrual. */
export function isApacCargoJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

