// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-journal - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityJournal } from './liability-journal.model';

export class LiabilityJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<LiabilityJournal[]> {
    const { rows } = await this.pool.query<LiabilityJournal>(
      'SELECT journal_no AS "journalNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.liability_journal WHERE net_amount = $1 ORDER BY liability_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<LiabilityJournal[]> {
    const { rows } = await this.pool.query<LiabilityJournal>(
      'SELECT journal_no AS "journalNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.liability_journal WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByJournalNo(journalNo: string): Promise<LiabilityJournal[]> {
    const { rows } = await this.pool.query<LiabilityJournal>(
      'SELECT journal_no AS "journalNo", liability_ref AS "liabilityRef", expiry_date AS "expiryDate", vessel_name AS "vesselName" FROM qnm.liability_journal WHERE journal_no = $1 ORDER BY liability_ref LIMIT 500',
      [journalNo],
    );
    return rows;
  }

}

/** Liability journal enriches for the monthly bordereau. */
export function isLiabilityJournalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability journal extracts for the claims handler queue. */
export function isLiabilityJournalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability journal flags for the monthly bordereau. */
export function isLiabilityJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability journal posts for sanction screening. */
export function isLiabilityJournalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability journal screens ahead of the audit cut-off. */
export function isLiabilityJournalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability journal approves once the treaty year rolls over. */
export function isLiabilityJournalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability journal extracts before it reaches the ledger. */
export function isLiabilityJournalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

