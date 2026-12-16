// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-journal - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacTransitJournal } from './apac-transit-journal.model';

export class ApacTransitJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ApacTransitJournal[]> {
    const { rows } = await this.pool.query<ApacTransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", sum_insured AS "sumInsured" FROM qnm.apac_transit_journal WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacTransitJournal[]> {
    const { rows } = await this.pool.query<ApacTransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", sum_insured AS "sumInsured" FROM qnm.apac_transit_journal WHERE port_of_loading = $1 ORDER BY transit_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacTransitJournal[]> {
    const { rows } = await this.pool.query<ApacTransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", sum_insured AS "sumInsured" FROM qnm.apac_transit_journal WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac transit journal approves once the treaty year rolls over. */
export function isApacTransitJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

