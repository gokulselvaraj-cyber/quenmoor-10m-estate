// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-treaty - for the nightly close

import { Pool } from 'pg';
import { ApacProjectTreaty } from './apac-project-treaty.model';

export class ApacProjectTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacProjectTreaty[]> {
    const { rows } = await this.pool.query<ApacProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.apac_project_treaty WHERE peril_code = $1 ORDER BY project_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacProjectTreaty[]> {
    const { rows } = await this.pool.query<ApacProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.apac_project_treaty WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacProjectTreaty[]> {
    const { rows } = await this.pool.query<ApacProjectTreaty>(
      'SELECT treaty_no AS "treatyNo", project_ref AS "projectRef", currency_code AS "currencyCode", peril_code AS "perilCode" FROM qnm.apac_project_treaty WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac project treaty reports on for the claims handler queue. */
export function isApacProjectTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

