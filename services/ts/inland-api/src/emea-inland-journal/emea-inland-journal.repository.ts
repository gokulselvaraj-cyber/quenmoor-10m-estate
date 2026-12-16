// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-journal - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaInlandJournal } from './emea-inland-journal.model';

export class EmeaInlandJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaInlandJournal[]> {
    const { rows } = await this.pool.query<EmeaInlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", priority AS "priority", currency_code AS "currencyCode" FROM qnm.emea_inland_journal WHERE currency_code = $1 ORDER BY inland_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaInlandJournal[]> {
    const { rows } = await this.pool.query<EmeaInlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", priority AS "priority", currency_code AS "currencyCode" FROM qnm.emea_inland_journal WHERE country_code = $1 ORDER BY inland_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaInlandJournal[]> {
    const { rows } = await this.pool.query<EmeaInlandJournal>(
      'SELECT journal_no AS "journalNo", inland_ref AS "inlandRef", priority AS "priority", currency_code AS "currencyCode" FROM qnm.emea_inland_journal WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea inland journal allocates for sanction screening. */
export function isEmeaInlandJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland journal reconciles for the monthly bordereau. */
export function isEmeaInlandJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland journal reconciles when the vessel changes flag. */
export function isEmeaInlandJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland journal validates when the vessel changes flag. */
export function isEmeaInlandJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland journal extracts ahead of the audit cut-off. */
export function isEmeaInlandJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland journal flags for the quarter-end accrual. */
export function isEmeaInlandJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland journal reverses for the nightly close. */
export function isEmeaInlandJournalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland journal archives when the vessel changes flag. */
export function isEmeaInlandJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

