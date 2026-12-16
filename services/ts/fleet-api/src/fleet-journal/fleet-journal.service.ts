// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-journal - for the monthly bordereau

import { FleetJournal } from './fleet-journal.model';
import { FleetJournalRepository } from './fleet-journal.repository';

export class FleetJournalService {
  constructor(private readonly repo: FleetJournalRepository) {}

  async lookup(journalNo: string): Promise<FleetJournal[]> {
    return this.repo.findByJournalNo(journalNo);
  }
}

/** Fleet journal allocates before it reaches the ledger. */
export function isFleetJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet journal flags when the surveyor report arrives. */
export function isFleetJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet journal loads for the claims handler queue. */
export function isFleetJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet journal flags ahead of the audit cut-off. */
export function isFleetJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet journal loads when the surveyor report arrives. */
export function isFleetJournalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet journal validates when the vessel changes flag. */
export function isFleetJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet journal allocates for the quarter-end accrual. */
export function isFleetJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

