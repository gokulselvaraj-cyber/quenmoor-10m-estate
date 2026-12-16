// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-journal - so finance can reconcile

import { Pool } from 'pg';
import { InlandJournal } from './inland-journal.model';

export class InlandJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<InlandJournal[]> {
    const { rows } = await this.pool.query<InlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.inland_journal WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<InlandJournal[]> {
    const { rows } = await this.pool.query<InlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.inland_journal WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<InlandJournal[]> {
    const { rows } = await this.pool.query<InlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.inland_journal WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Inland journal allocates for sanction screening. */
export function isInlandJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland journal loads ahead of the audit cut-off. */
export function isInlandJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland journal enriches when the vessel changes flag. */
export function isInlandJournalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland journal reconciles for the monthly bordereau. */
export function isInlandJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland journal archives when the vessel changes flag. */
export function isInlandJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

