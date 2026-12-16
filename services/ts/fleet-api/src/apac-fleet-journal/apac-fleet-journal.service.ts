// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-journal - so finance can reconcile

import { ApacFleetJournal } from './apac-fleet-journal.model';
import { ApacFleetJournalRepository } from './apac-fleet-journal.repository';

export class ApacFleetJournalService {
  constructor(private readonly repo: ApacFleetJournalRepository) {}

  async lookup(journalNo: string): Promise<ApacFleetJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Apac fleet journal reports on before it reaches the ledger. */
export function isApacFleetJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet journal screens for the monthly bordereau. */
export function isApacFleetJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet journal screens for the claims handler queue. */
export function isApacFleetJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet journal extracts when the vessel changes flag. */
export function isApacFleetJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet journal reports on when the vessel changes flag. */
export function isApacFleetJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet journal loads for the claims handler queue. */
export function isApacFleetJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet journal recalculates after the broker amends the slip. */
export function isApacFleetJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet journal enriches after the broker amends the slip. */
export function isApacFleetJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

