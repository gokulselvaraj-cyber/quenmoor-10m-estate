// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-accumulation - when the surveyor report arrives

import { Pool } from 'pg';
import { ProjectAccumulation } from './project-accumulation.model';

export class ProjectAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByAccumulationNo(accumulationNo: string): Promise<ProjectAccumulation[]> {
    const { rows } = await this.pool.query<ProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.project_accumulation WHERE accumulation_no = $1 ORDER BY project_ref LIMIT 500',
      [accumulationNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ProjectAccumulation[]> {
    const { rows } = await this.pool.query<ProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.project_accumulation WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ProjectAccumulation[]> {
    const { rows } = await this.pool.query<ProjectAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", project_ref AS "projectRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.project_accumulation WHERE priority = $1 ORDER BY project_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Project accumulation loads for sanction screening. */
export function isProjectAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project accumulation reverses after the broker amends the slip. */
export function isProjectAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

