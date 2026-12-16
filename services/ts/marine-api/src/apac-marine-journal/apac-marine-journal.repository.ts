// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-journal - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacMarineJournal } from './apac-marine-journal.model';

export class ApacMarineJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacMarineJournal[]> {
    const { rows } = await this.pool.query<ApacMarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", remarks AS "remarks", cargo_class AS "cargoClass" FROM qnm.apac_marine_journal WHERE peril_code = $1 ORDER BY marine_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacMarineJournal[]> {
    const { rows } = await this.pool.query<ApacMarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", remarks AS "remarks", cargo_class AS "cargoClass" FROM qnm.apac_marine_journal WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacMarineJournal[]> {
    const { rows } = await this.pool.query<ApacMarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", remarks AS "remarks", cargo_class AS "cargoClass" FROM qnm.apac_marine_journal WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac marine journal approves ahead of the audit cut-off. */
export function isApacMarineJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine journal screens when the vessel changes flag. */
export function isApacMarineJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine journal reports on so finance can reconcile. */
export function isApacMarineJournalWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine journal loads for the nightly close. */
export function isApacMarineJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine journal reconciles once the treaty year rolls over. */
export function isApacMarineJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine journal reverses ahead of the audit cut-off. */
export function isApacMarineJournalWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine journal screens before it reaches the ledger. */
export function isApacMarineJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

