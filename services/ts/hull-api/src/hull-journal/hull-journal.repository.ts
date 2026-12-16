// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-journal - for sanction screening

import { Pool } from 'pg';
import { HullJournal } from './hull-journal.model';

export class HullJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByJournalNo(journalNo: string): Promise<HullJournal[]> {
    const { rows } = await this.pool.query<HullJournal>(
      'SELECT journal_no AS "journalNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", sum_insured AS "sumInsured" FROM qnm.hull_journal WHERE journal_no = $1 ORDER BY hull_ref LIMIT 500',
      [journalNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<HullJournal[]> {
    const { rows } = await this.pool.query<HullJournal>(
      'SELECT journal_no AS "journalNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", sum_insured AS "sumInsured" FROM qnm.hull_journal WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<HullJournal[]> {
    const { rows } = await this.pool.query<HullJournal>(
      'SELECT journal_no AS "journalNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", sum_insured AS "sumInsured" FROM qnm.hull_journal WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Hull journal loads once the treaty year rolls over. */
export function isHullJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull journal screens once the treaty year rolls over. */
export function isHullJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull journal re-rates for sanction screening. */
export function isHullJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull journal approves after the broker amends the slip. */
export function isHullJournalWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

