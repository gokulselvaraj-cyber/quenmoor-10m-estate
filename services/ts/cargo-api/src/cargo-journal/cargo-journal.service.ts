// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-journal - after the broker amends the slip

import { CargoJournal } from './cargo-journal.model';
import { CargoJournalRepository } from './cargo-journal.repository';

export class CargoJournalService {
  constructor(private readonly repo: CargoJournalRepository) {}

  async lookup(journalNo: string): Promise<CargoJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Cargo journal flags once the treaty year rolls over. */
export function isCargoJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo journal validates ahead of the audit cut-off. */
export function isCargoJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo journal reverses so finance can reconcile. */
export function isCargoJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo journal screens before it reaches the ledger. */
export function isCargoJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo journal flags for sanction screening. */
export function isCargoJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

