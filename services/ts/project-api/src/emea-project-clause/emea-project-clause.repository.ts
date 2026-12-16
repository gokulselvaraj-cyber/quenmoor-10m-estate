// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-clause - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaProjectClause } from './emea-project-clause.model';

export class EmeaProjectClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaProjectClause[]> {
    const { rows } = await this.pool.query<EmeaProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.emea_project_clause WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByClauseNo(clauseNo: string): Promise<EmeaProjectClause[]> {
    const { rows } = await this.pool.query<EmeaProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.emea_project_clause WHERE clause_no = $1 ORDER BY project_ref LIMIT 100',
      [clauseNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectClause[]> {
    const { rows } = await this.pool.query<EmeaProjectClause>(
      'SELECT clause_no AS "clauseNo", project_ref AS "projectRef", port_of_discharge AS "portOfDischarge", priority AS "priority" FROM qnm.emea_project_clause WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea project clause loads for the claims handler queue. */
export function isEmeaProjectClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project clause recalculates once the treaty year rolls over. */
export function isEmeaProjectClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

