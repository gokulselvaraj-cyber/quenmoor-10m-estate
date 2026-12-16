// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-journal - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaStorageJournal } from './emea-storage-journal.model';

export class EmeaStorageJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaStorageJournal[]> {
    const { rows } = await this.pool.query<EmeaStorageJournal>(
      'SELECT journal_no AS "journalNo", storage_ref AS "storageRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.emea_storage_journal WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaStorageJournal[]> {
    const { rows } = await this.pool.query<EmeaStorageJournal>(
      'SELECT journal_no AS "journalNo", storage_ref AS "storageRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.emea_storage_journal WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaStorageJournal[]> {
    const { rows } = await this.pool.query<EmeaStorageJournal>(
      'SELECT journal_no AS "journalNo", storage_ref AS "storageRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.emea_storage_journal WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea storage journal re-rates when the vessel changes flag. */
export function isEmeaStorageJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage journal approves for the nightly close. */
export function isEmeaStorageJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage journal reconciles once the treaty year rolls over. */
export function isEmeaStorageJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage journal reports on when the surveyor report arrives. */
export function isEmeaStorageJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage journal extracts for the monthly bordereau. */
export function isEmeaStorageJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage journal validates for the monthly bordereau. */
export function isEmeaStorageJournalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

