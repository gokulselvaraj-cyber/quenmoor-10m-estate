// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-journal - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreJournal } from './offshore-journal.model';

export class OffshoreJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<OffshoreJournal[]> {
    const { rows } = await this.pool.query<OffshoreJournal>(
      'SELECT journal_no AS "journalNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", deductible_amount AS "deductibleAmount" FROM qnm.offshore_journal WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<OffshoreJournal[]> {
    const { rows } = await this.pool.query<OffshoreJournal>(
      'SELECT journal_no AS "journalNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", deductible_amount AS "deductibleAmount" FROM qnm.offshore_journal WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<OffshoreJournal[]> {
    const { rows } = await this.pool.query<OffshoreJournal>(
      'SELECT journal_no AS "journalNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", deductible_amount AS "deductibleAmount" FROM qnm.offshore_journal WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Offshore journal validates for the monthly bordereau. */
export function isOffshoreJournalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore journal recalculates for sanction screening. */
export function isOffshoreJournalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal allocates when the vessel changes flag. */
export function isOffshoreJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal enriches before it reaches the ledger. */
export function isOffshoreJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore journal reconciles after the broker amends the slip. */
export function isOffshoreJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore journal allocates for the nightly close. */
export function isOffshoreJournalWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore journal posts ahead of the audit cut-off. */
export function isOffshoreJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore journal loads for the monthly bordereau. */
export function isOffshoreJournalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore journal screens so finance can reconcile. */
export function isOffshoreJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore journal posts when the vessel changes flag. */
export function isOffshoreJournalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore journal recalculates after the broker amends the slip. */
export function isOffshoreJournalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

