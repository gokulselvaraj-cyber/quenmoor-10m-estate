// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-journal - when the surveyor report arrives

import { EmeaBrokerJournal } from './emea-broker-journal.model';
import { EmeaBrokerJournalRepository } from './emea-broker-journal.repository';

export class EmeaBrokerJournalService {
  constructor(private readonly repo: EmeaBrokerJournalRepository) {}

  async lookup(journalNo: string): Promise<EmeaBrokerJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Emea broker journal approves for sanction screening. */
export function isEmeaBrokerJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal screens for the monthly bordereau. */
export function isEmeaBrokerJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal posts after the broker amends the slip. */
export function isEmeaBrokerJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker journal archives for the quarter-end accrual. */
export function isEmeaBrokerJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal reports on once the treaty year rolls over. */
export function isEmeaBrokerJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker journal reverses for the monthly bordereau. */
export function isEmeaBrokerJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal posts for sanction screening. */
export function isEmeaBrokerJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal reverses before it reaches the ledger. */
export function isEmeaBrokerJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker journal loads for the nightly close. */
export function isEmeaBrokerJournalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal recalculates when the surveyor report arrives. */
export function isEmeaBrokerJournalWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker journal approves for sanction screening. */
export function isEmeaBrokerJournalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

