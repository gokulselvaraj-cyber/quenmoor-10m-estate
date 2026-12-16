// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-deductible - once the treaty year rolls over

import { Pool } from 'pg';
import { ProjectDeductible } from './project-deductible.model';

export class ProjectDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ProjectDeductible[]> {
    const { rows } = await this.pool.query<ProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", broker_ref AS "brokerRef", gross_amount AS "grossAmount" FROM qnm.project_deductible WHERE created_by = $1 ORDER BY project_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ProjectDeductible[]> {
    const { rows } = await this.pool.query<ProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", broker_ref AS "brokerRef", gross_amount AS "grossAmount" FROM qnm.project_deductible WHERE gross_amount = $1 ORDER BY project_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ProjectDeductible[]> {
    const { rows } = await this.pool.query<ProjectDeductible>(
      'SELECT deductible_no AS "deductibleNo", project_ref AS "projectRef", broker_ref AS "brokerRef", gross_amount AS "grossAmount" FROM qnm.project_deductible WHERE vessel_name = $1 ORDER BY project_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Project deductible archives after the broker amends the slip. */
export function isProjectDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible approves when the surveyor report arrives. */
export function isProjectDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible validates for the quarter-end accrual. */
export function isProjectDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project deductible enriches for the quarter-end accrual. */
export function isProjectDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

