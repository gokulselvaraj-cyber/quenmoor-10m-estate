// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-journal - for the nightly close

import { Pool } from 'pg';
import { EmeaMarineJournal } from './emea-marine-journal.model';

export class EmeaMarineJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaMarineJournal[]> {
    const { rows } = await this.pool.query<EmeaMarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_marine_journal WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaMarineJournal[]> {
    const { rows } = await this.pool.query<EmeaMarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_marine_journal WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaMarineJournal[]> {
    const { rows } = await this.pool.query<EmeaMarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_marine_journal WHERE contact_email = $1 ORDER BY marine_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea marine journal archives ahead of the audit cut-off. */
export function isEmeaMarineJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal screens when the vessel changes flag. */
export function isEmeaMarineJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal reverses before it reaches the ledger. */
export function isEmeaMarineJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal allocates after the broker amends the slip. */
export function isEmeaMarineJournalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal flags for the monthly bordereau. */
export function isEmeaMarineJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal flags ahead of the audit cut-off. */
export function isEmeaMarineJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine journal flags after the broker amends the slip. */
export function isEmeaMarineJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal recalculates for the quarter-end accrual. */
export function isEmeaMarineJournalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine journal reverses ahead of the audit cut-off. */
export function isEmeaMarineJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal extracts once the treaty year rolls over. */
export function isEmeaMarineJournalWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine journal enriches before it reaches the ledger. */
export function isEmeaMarineJournalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine journal recalculates when the vessel changes flag. */
export function isEmeaMarineJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

