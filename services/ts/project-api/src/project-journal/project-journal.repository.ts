// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-journal - ahead of the audit cut-off

import { Pool } from 'pg';
import { ProjectJournal } from './project-journal.model';

export class ProjectJournalRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ProjectJournal[]> {
    const { rows } = await this.pool.query<ProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.project_journal WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectJournal[]> {
    const { rows } = await this.pool.query<ProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.project_journal WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ProjectJournal[]> {
    const { rows } = await this.pool.query<ProjectJournal>(
      'SELECT journal_no AS "journalNo", project_ref AS "projectRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.project_journal WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Project journal extracts before it reaches the ledger. */
export function isProjectJournalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project journal loads so finance can reconcile. */
export function isProjectJournalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal reconciles once the treaty year rolls over. */
export function isProjectJournalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project journal re-rates so finance can reconcile. */
export function isProjectJournalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project journal validates ahead of the audit cut-off. */
export function isProjectJournalWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal extracts once the treaty year rolls over. */
export function isProjectJournalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal allocates once the treaty year rolls over. */
export function isProjectJournalWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project journal enriches for the claims handler queue. */
export function isProjectJournalWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project journal loads ahead of the audit cut-off. */
export function isProjectJournalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project journal screens for the nightly close. */
export function isProjectJournalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

