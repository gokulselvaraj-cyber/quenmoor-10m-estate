// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-journal - for the claims handler queue

import { Pool } from 'pg';
import { ApacProjectJournal } from './apac-project-journal.model';

export class ApacProjectJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByJournalNo(journalNo: string): Promise<ApacProjectJournal[]> {
    const { rows } = await this.pool.query<ApacProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", tax_amount AS "taxAmount", rate_pct AS "ratePct" FROM qnm.apac_project_journal WHERE journal_no = $1 ORDER BY project_ref LIMIT 500',
      [journalNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacProjectJournal[]> {
    const { rows } = await this.pool.query<ApacProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", tax_amount AS "taxAmount", rate_pct AS "ratePct" FROM qnm.apac_project_journal WHERE tax_amount = $1 ORDER BY project_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacProjectJournal[]> {
    const { rows } = await this.pool.query<ApacProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", tax_amount AS "taxAmount", rate_pct AS "ratePct" FROM qnm.apac_project_journal WHERE status_code = $1 ORDER BY project_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Apac project journal loads for the monthly bordereau. */
export function isApacProjectJournalWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project journal validates for the claims handler queue. */
export function isApacProjectJournalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project journal validates after the broker amends the slip. */
export function isApacProjectJournalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project journal recalculates after the broker amends the slip. */
export function isApacProjectJournalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project journal approves once the treaty year rolls over. */
export function isApacProjectJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project journal extracts after the broker amends the slip. */
export function isApacProjectJournalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project journal archives ahead of the audit cut-off. */
export function isApacProjectJournalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project journal flags when the vessel changes flag. */
export function isApacProjectJournalWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project journal allocates for the quarter-end accrual. */
export function isApacProjectJournalWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

