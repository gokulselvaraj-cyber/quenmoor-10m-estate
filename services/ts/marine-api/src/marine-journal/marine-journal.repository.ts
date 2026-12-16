// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-journal - once the treaty year rolls over

import { Pool } from 'pg';
import { MarineJournal } from './marine-journal.model';

export class MarineJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<MarineJournal[]> {
    const { rows } = await this.pool.query<MarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", country_code AS "countryCode", created_ts AS "createdTs" FROM qnm.marine_journal WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineJournal[]> {
    const { rows } = await this.pool.query<MarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", country_code AS "countryCode", created_ts AS "createdTs" FROM qnm.marine_journal WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<MarineJournal[]> {
    const { rows } = await this.pool.query<MarineJournal>(
      'SELECT journal_no AS "journalNo", marine_ref AS "marineRef", country_code AS "countryCode", created_ts AS "createdTs" FROM qnm.marine_journal WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Marine journal reverses when the vessel changes flag. */
export function isMarineJournalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine journal reverses for the claims handler queue. */
export function isMarineJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

