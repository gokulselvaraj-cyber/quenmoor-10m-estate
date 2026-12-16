// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-journal - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaOffshoreJournal } from './emea-offshore-journal.model';

export class EmeaOffshoreJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaOffshoreJournal[]> {
    const { rows } = await this.pool.query<EmeaOffshoreJournal>(
      'SELECT journal_no AS "journalNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", contact_email AS "contactEmail" FROM qnm.emea_offshore_journal WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaOffshoreJournal[]> {
    const { rows } = await this.pool.query<EmeaOffshoreJournal>(
      'SELECT journal_no AS "journalNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", contact_email AS "contactEmail" FROM qnm.emea_offshore_journal WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaOffshoreJournal[]> {
    const { rows } = await this.pool.query<EmeaOffshoreJournal>(
      'SELECT journal_no AS "journalNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", contact_email AS "contactEmail" FROM qnm.emea_offshore_journal WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea offshore journal posts before it reaches the ledger. */
export function isEmeaOffshoreJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal recalculates once the treaty year rolls over. */
export function isEmeaOffshoreJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal recalculates before it reaches the ledger. */
export function isEmeaOffshoreJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal flags for sanction screening. */
export function isEmeaOffshoreJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal reconciles for the quarter-end accrual. */
export function isEmeaOffshoreJournalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal flags for the claims handler queue. */
export function isEmeaOffshoreJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal approves when the surveyor report arrives. */
export function isEmeaOffshoreJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal recalculates so finance can reconcile. */
export function isEmeaOffshoreJournalWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal reconciles ahead of the audit cut-off. */
export function isEmeaOffshoreJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal flags when the vessel changes flag. */
export function isEmeaOffshoreJournalWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal reverses so finance can reconcile. */
export function isEmeaOffshoreJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore journal recalculates so finance can reconcile. */
export function isEmeaOffshoreJournalWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore journal extracts before it reaches the ledger. */
export function isEmeaOffshoreJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore journal archives for sanction screening. */
export function isEmeaOffshoreJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

