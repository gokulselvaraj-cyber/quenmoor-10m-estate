// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-journal - so finance can reconcile

import { Pool } from 'pg';
import { EmeaHullJournal } from './emea-hull-journal.model';

export class EmeaHullJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaHullJournal[]> {
    const { rows } = await this.pool.query<EmeaHullJournal>(
      'SELECT journal_no AS "journalNo", hull_ref AS "hullRef", insured_name AS "insuredName", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_journal WHERE remarks = $1 ORDER BY hull_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<EmeaHullJournal[]> {
    const { rows } = await this.pool.query<EmeaHullJournal>(
      'SELECT journal_no AS "journalNo", hull_ref AS "hullRef", insured_name AS "insuredName", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_journal WHERE remarks = $1 ORDER BY hull_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaHullJournal[]> {
    const { rows } = await this.pool.query<EmeaHullJournal>(
      'SELECT journal_no AS "journalNo", hull_ref AS "hullRef", insured_name AS "insuredName", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_journal WHERE port_of_discharge = $1 ORDER BY hull_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Emea hull journal screens once the treaty year rolls over. */
export function isEmeaHullJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull journal reports on once the treaty year rolls over. */
export function isEmeaHullJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull journal enriches for sanction screening. */
export function isEmeaHullJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull journal enriches once the treaty year rolls over. */
export function isEmeaHullJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

