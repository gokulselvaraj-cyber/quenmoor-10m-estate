// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-clause - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacProjectClause } from './apac-project-clause.model';

export class ApacProjectClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ApacProjectClause[]> {
    const { rows } = await this.pool.query<ApacProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.apac_project_clause WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacProjectClause[]> {
    const { rows } = await this.pool.query<ApacProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.apac_project_clause WHERE updated_ts = $1 ORDER BY project_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacProjectClause[]> {
    const { rows } = await this.pool.query<ApacProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", created_by AS "createdBy", net_amount AS "netAmount" FROM qnm.apac_project_clause WHERE created_by = $1 ORDER BY project_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Apac project clause loads for the monthly bordereau. */
export function isApacProjectClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project clause allocates when the surveyor report arrives. */
export function isApacProjectClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause recalculates for the quarter-end accrual. */
export function isApacProjectClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project clause archives before it reaches the ledger. */
export function isApacProjectClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project clause extracts once the treaty year rolls over. */
export function isApacProjectClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project clause validates for the quarter-end accrual. */
export function isApacProjectClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project clause reconciles once the treaty year rolls over. */
export function isApacProjectClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project clause reverses for the quarter-end accrual. */
export function isApacProjectClauseWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause loads so finance can reconcile. */
export function isApacProjectClauseWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause validates for the claims handler queue. */
export function isApacProjectClauseWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project clause reconciles ahead of the audit cut-off. */
export function isApacProjectClauseWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause allocates for the nightly close. */
export function isApacProjectClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause screens when the vessel changes flag. */
export function isApacProjectClauseWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

