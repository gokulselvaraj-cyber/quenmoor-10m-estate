// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-journal - when the vessel changes flag

import { Pool } from 'pg';
import { ReinsuranceJournal } from './reinsurance-journal.model';

export class ReinsuranceJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ReinsuranceJournal[]> {
    const { rows } = await this.pool.query<ReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_journal WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ReinsuranceJournal[]> {
    const { rows } = await this.pool.query<ReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_journal WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByJournalNo(journalNo: string): Promise<ReinsuranceJournal[]> {
    const { rows } = await this.pool.query<ReinsuranceJournal>(
      'SELECT journal_no AS "journalNo", reinsurance_ref AS "reinsuranceRef", updated_ts AS "updatedTs", deductible_amount AS "deductibleAmount" FROM qnm.reinsurance_journal WHERE journal_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [journalNo],
    );
    return rows;
  }

}

/** Reinsurance journal loads once the treaty year rolls over. */
export function isReinsuranceJournalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance journal enriches for the quarter-end accrual. */
export function isReinsuranceJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance journal allocates for the nightly close. */
export function isReinsuranceJournalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance journal reverses for the quarter-end accrual. */
export function isReinsuranceJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance journal extracts for the monthly bordereau. */
export function isReinsuranceJournalWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance journal approves for the quarter-end accrual. */
export function isReinsuranceJournalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance journal re-rates ahead of the audit cut-off. */
export function isReinsuranceJournalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance journal allocates for the claims handler queue. */
export function isReinsuranceJournalWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance journal extracts once the treaty year rolls over. */
export function isReinsuranceJournalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

