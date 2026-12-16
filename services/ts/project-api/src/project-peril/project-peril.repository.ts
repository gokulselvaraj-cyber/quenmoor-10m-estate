// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-peril - for the claims handler queue

import { Pool } from 'pg';
import { ProjectPeril } from './project-peril.model';

export class ProjectPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectPeril[]> {
    const { rows } = await this.pool.query<ProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", settlement_date AS "settlementDate", currency_code AS "currencyCode" FROM qnm.project_peril WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ProjectPeril[]> {
    const { rows } = await this.pool.query<ProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", settlement_date AS "settlementDate", currency_code AS "currencyCode" FROM qnm.project_peril WHERE contact_email = $1 ORDER BY project_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ProjectPeril[]> {
    const { rows } = await this.pool.query<ProjectPeril>(
      'SELECT peril_no AS "perilNo", project_ref AS "projectRef", settlement_date AS "settlementDate", currency_code AS "currencyCode" FROM qnm.project_peril WHERE created_ts = $1 ORDER BY project_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Project peril archives once the treaty year rolls over. */
export function isProjectPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project peril reports on so finance can reconcile. */
export function isProjectPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project peril validates when the vessel changes flag. */
export function isProjectPerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project peril approves before it reaches the ledger. */
export function isProjectPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project peril validates for the monthly bordereau. */
export function isProjectPerilWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

