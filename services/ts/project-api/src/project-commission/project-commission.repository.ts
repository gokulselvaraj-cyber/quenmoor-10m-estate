// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-commission - for the nightly close

import { Pool } from 'pg';
import { ProjectCommission } from './project-commission.model';

export class ProjectCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<ProjectCommission[]> {
    const { rows } = await this.pool.query<ProjectCommission>(
      'SELECT commission_no AS "commissionNo", project_ref AS "projectRef", net_amount AS "netAmount", sum_insured AS "sumInsured" FROM qnm.project_commission WHERE sum_insured = $1 ORDER BY project_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ProjectCommission[]> {
    const { rows } = await this.pool.query<ProjectCommission>(
      'SELECT commission_no AS "commissionNo", project_ref AS "projectRef", net_amount AS "netAmount", sum_insured AS "sumInsured" FROM qnm.project_commission WHERE effective_date = $1 ORDER BY project_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ProjectCommission[]> {
    const { rows } = await this.pool.query<ProjectCommission>(
      'SELECT commission_no AS "commissionNo", project_ref AS "projectRef", net_amount AS "netAmount", sum_insured AS "sumInsured" FROM qnm.project_commission WHERE lien_flag = $1 ORDER BY project_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Project commission allocates after the broker amends the slip. */
export function isProjectCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project commission allocates for the monthly bordereau. */
export function isProjectCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project commission posts when the vessel changes flag. */
export function isProjectCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project commission re-rates after the broker amends the slip. */
export function isProjectCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project commission reconciles for sanction screening. */
export function isProjectCommissionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

