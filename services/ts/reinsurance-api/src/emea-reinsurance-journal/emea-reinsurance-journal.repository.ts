// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-journal - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaReinsuranceJournal } from './emea-reinsurance-journal.model';

export class EmeaReinsuranceJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<EmeaReinsuranceJournal[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_reinsurance_journal WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaReinsuranceJournal[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_reinsurance_journal WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaReinsuranceJournal[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", currency_code AS "currencyCode", quantity AS "quantity" FROM qnm.emea_reinsurance_journal WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea reinsurance journal reconciles so finance can reconcile. */
export function isEmeaReinsuranceJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal enriches for the nightly close. */
export function isEmeaReinsuranceJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal validates so finance can reconcile. */
export function isEmeaReinsuranceJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal posts ahead of the audit cut-off. */
export function isEmeaReinsuranceJournalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal loads after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal approves after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal reverses ahead of the audit cut-off. */
export function isEmeaReinsuranceJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal recalculates once the treaty year rolls over. */
export function isEmeaReinsuranceJournalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal flags so finance can reconcile. */
export function isEmeaReinsuranceJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance journal enriches after the broker amends the slip. */
export function isEmeaReinsuranceJournalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

