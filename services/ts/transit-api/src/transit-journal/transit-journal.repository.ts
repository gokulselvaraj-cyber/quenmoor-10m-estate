// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-journal - ahead of the audit cut-off

import { Pool } from 'pg';
import { TransitJournal } from './transit-journal.model';

export class TransitJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<TransitJournal[]> {
    const { rows } = await this.pool.query<TransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.transit_journal WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByJournalNo(journalNo: string): Promise<TransitJournal[]> {
    const { rows } = await this.pool.query<TransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.transit_journal WHERE journal_no = $1 ORDER BY transit_ref LIMIT 100',
      [journalNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<TransitJournal[]> {
    const { rows } = await this.pool.query<TransitJournal>(
      'SELECT journal_no AS "journalNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.transit_journal WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Transit journal reverses for the nightly close. */
export function isTransitJournalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit journal approves before it reaches the ledger. */
export function isTransitJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit journal archives for the nightly close. */
export function isTransitJournalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal re-rates after the broker amends the slip. */
export function isTransitJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit journal posts after the broker amends the slip. */
export function isTransitJournalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal flags ahead of the audit cut-off. */
export function isTransitJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit journal flags for the nightly close. */
export function isTransitJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal extracts so finance can reconcile. */
export function isTransitJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal reports on when the surveyor report arrives. */
export function isTransitJournalWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit journal recalculates after the broker amends the slip. */
export function isTransitJournalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

