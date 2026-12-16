// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-deductible - for the nightly close

import { Pool } from 'pg';
import { ApacProjectDeductible } from './apac-project-deductible.model';

export class ApacProjectDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacProjectDeductible[]> {
    const { rows } = await this.pool.query<ApacProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", net_amount AS "netAmount", peril_code AS "perilCode" FROM qnm.apac_project_deductible WHERE net_amount = $1 ORDER BY project_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacProjectDeductible[]> {
    const { rows } = await this.pool.query<ApacProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", net_amount AS "netAmount", peril_code AS "perilCode" FROM qnm.apac_project_deductible WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ApacProjectDeductible[]> {
    const { rows } = await this.pool.query<ApacProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", net_amount AS "netAmount", peril_code AS "perilCode" FROM qnm.apac_project_deductible WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

}

/** Apac project deductible reports on for the quarter-end accrual. */
export function isApacProjectDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project deductible posts before it reaches the ledger. */
export function isApacProjectDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

