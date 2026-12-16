// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-journal - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaLiabilityJournal } from './emea-liability-journal.model';

export class EmeaLiabilityJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaLiabilityJournal[]> {
    const { rows } = await this.pool.query<EmeaLiabilityJournal>(
      'SELECT journal_no AS "journalNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", voyage_ref AS "voyageRef" FROM qnm.emea_liability_journal WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaLiabilityJournal[]> {
    const { rows } = await this.pool.query<EmeaLiabilityJournal>(
      'SELECT journal_no AS "journalNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", voyage_ref AS "voyageRef" FROM qnm.emea_liability_journal WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaLiabilityJournal[]> {
    const { rows } = await this.pool.query<EmeaLiabilityJournal>(
      'SELECT journal_no AS "journalNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", voyage_ref AS "voyageRef" FROM qnm.emea_liability_journal WHERE broker_ref = $1 ORDER BY liability_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Emea liability journal reports on ahead of the audit cut-off. */
export function isEmeaLiabilityJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability journal reports on so finance can reconcile. */
export function isEmeaLiabilityJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal extracts so finance can reconcile. */
export function isEmeaLiabilityJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal posts so finance can reconcile. */
export function isEmeaLiabilityJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability journal allocates for sanction screening. */
export function isEmeaLiabilityJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

