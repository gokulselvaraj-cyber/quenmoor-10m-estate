// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-treaty - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaProjectTreaty } from './emea-project-treaty.model';

export class EmeaProjectTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyNo(treatyNo: string): Promise<EmeaProjectTreaty[]> {
    const { rows } = await this.pool.query<EmeaProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.emea_project_treaty WHERE treaty_no = $1 ORDER BY project_ref LIMIT 500',
      [treatyNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaProjectTreaty[]> {
    const { rows } = await this.pool.query<EmeaProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.emea_project_treaty WHERE settlement_date = $1 ORDER BY project_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByTreatyNo2(treatyNo: string): Promise<EmeaProjectTreaty[]> {
    const { rows } = await this.pool.query<EmeaProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", effective_date AS "effectiveDate", voyage_ref AS "voyageRef" FROM qnm.emea_project_treaty WHERE treaty_no = $1 ORDER BY project_ref LIMIT 100',
      [treatyNo],
    );
    return rows;
  }

}

/** Emea project treaty reverses ahead of the audit cut-off. */
export function isEmeaProjectTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

