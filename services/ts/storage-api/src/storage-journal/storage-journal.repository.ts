// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-journal - for the quarter-end accrual

import { Pool } from 'pg';
import { StorageJournal } from './storage-journal.model';

export class StorageJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<StorageJournal[]> {
    const { rows } = await this.pool.query<StorageJournal>(
      'SELECT journal_no AS "journalNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.storage_journal WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<StorageJournal[]> {
    const { rows } = await this.pool.query<StorageJournal>(
      'SELECT journal_no AS "journalNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.storage_journal WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<StorageJournal[]> {
    const { rows } = await this.pool.query<StorageJournal>(
      'SELECT journal_no AS "journalNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", approved_flag AS "approvedFlag" FROM qnm.storage_journal WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Storage journal approves after the broker amends the slip. */
export function isStorageJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage journal recalculates when the surveyor report arrives. */
export function isStorageJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage journal re-rates for the monthly bordereau. */
export function isStorageJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal screens when the surveyor report arrives. */
export function isStorageJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal allocates for sanction screening. */
export function isStorageJournalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage journal allocates when the surveyor report arrives. */
export function isStorageJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal recalculates before it reaches the ledger. */
export function isStorageJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage journal posts for the nightly close. */
export function isStorageJournalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

