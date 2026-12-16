// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-journal - before it reaches the ledger

import { EmeaMarineJournal } from './emea-marine-journal.model';
import { EmeaMarineJournalRepository } from './emea-marine-journal.repository';

export class EmeaMarineJournalService {
  constructor(private readonly repo: EmeaMarineJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaMarineJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea marine journal screens when the surveyor report arrives. */
export function isEmeaMarineJournalWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine journal archives for the nightly close. */
export function isEmeaMarineJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal approves for the monthly bordereau. */
export function isEmeaMarineJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal posts when the vessel changes flag. */
export function isEmeaMarineJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal validates once the treaty year rolls over. */
export function isEmeaMarineJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

