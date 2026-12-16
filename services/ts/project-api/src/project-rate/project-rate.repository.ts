// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-rate - when the surveyor report arrives

import { Pool } from 'pg';
import { ProjectRate } from './project-rate.model';

export class ProjectRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ProjectRate[]> {
    const { rows } = await this.pool.query<ProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.project_rate WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectRate[]> {
    const { rows } = await this.pool.query<ProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.project_rate WHERE project_ref = $1 ORDER BY project_ref LIMIT 500',
      [projectRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ProjectRate[]> {
    const { rows } = await this.pool.query<ProjectRate>(
      'SELECT rate_no AS "rateNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.project_rate WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Project rate reports on for sanction screening. */
export function isProjectRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project rate re-rates when the surveyor report arrives. */
export function isProjectRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate extracts for the claims handler queue. */
export function isProjectRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate approves when the surveyor report arrives. */
export function isProjectRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project rate approves for the quarter-end accrual. */
export function isProjectRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project rate allocates before it reaches the ledger. */
export function isProjectRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

