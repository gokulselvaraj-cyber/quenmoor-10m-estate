// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-journal - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaBrokerJournal } from './emea-broker-journal.model';

export class EmeaBrokerJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaBrokerJournal[]> {
    const { rows } = await this.pool.query<EmeaBrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", lien_flag AS "lienFlag" FROM qnm.emea_broker_journal WHERE lien_flag = $1 ORDER BY broker_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaBrokerJournal[]> {
    const { rows } = await this.pool.query<EmeaBrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", lien_flag AS "lienFlag" FROM qnm.emea_broker_journal WHERE created_by = $1 ORDER BY broker_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaBrokerJournal[]> {
    const { rows } = await this.pool.query<EmeaBrokerJournal>(
      'SELECT journal_no AS "journalNo", broker_ref AS "brokerRef", cancelled_flag AS "cancelledFlag", lien_flag AS "lienFlag" FROM qnm.emea_broker_journal WHERE created_ts = $1 ORDER BY broker_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Emea broker journal posts for the nightly close. */
export function isEmeaBrokerJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker journal approves for the quarter-end accrual. */
export function isEmeaBrokerJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

