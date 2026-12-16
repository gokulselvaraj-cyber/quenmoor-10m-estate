// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-cancellation - once the treaty year rolls over

import { Pool } from 'pg';
import { ProjectCancellation } from './project-cancellation.model';

export class ProjectCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ProjectCancellation[]> {
    const { rows } = await this.pool.query<ProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.project_cancellation WHERE country_code = $1 ORDER BY project_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ProjectCancellation[]> {
    const { rows } = await this.pool.query<ProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.project_cancellation WHERE cargo_class = $1 ORDER BY project_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByProjectRef(projectRef: string): Promise<ProjectCancellation[]> {
    const { rows } = await this.pool.query<ProjectCancellation>(
      'SELECT cancellation_no AS "cancellationNo", project_ref AS "projectRef", treaty_ref AS "treatyRef", voyage_ref AS "voyageRef" FROM qnm.project_cancellation WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

}

/** Project cancellation archives so finance can reconcile. */
export function isProjectCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project cancellation recalculates for the nightly close. */
export function isProjectCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

