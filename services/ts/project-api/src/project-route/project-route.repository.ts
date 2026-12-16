// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-route - for the claims handler queue

import { Pool } from 'pg';
import { ProjectRoute } from './project-route.model';

export class ProjectRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectRoute[]> {
    const { rows } = await this.pool.query<ProjectRoute>(
      'SELECT route_no AS "routeNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.project_route WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ProjectRoute[]> {
    const { rows } = await this.pool.query<ProjectRoute>(
      'SELECT route_no AS "routeNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.project_route WHERE container_count = $1 ORDER BY project_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ProjectRoute[]> {
    const { rows } = await this.pool.query<ProjectRoute>(
      'SELECT route_no AS "routeNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.project_route WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Project route allocates for the nightly close. */
export function isProjectRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route validates for the claims handler queue. */
export function isProjectRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route screens when the surveyor report arrives. */
export function isProjectRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route reports on when the vessel changes flag. */
export function isProjectRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route approves ahead of the audit cut-off. */
export function isProjectRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route loads so finance can reconcile. */
export function isProjectRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route reports on for the claims handler queue. */
export function isProjectRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route reconciles for the claims handler queue. */
export function isProjectRouteWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project route extracts for the quarter-end accrual. */
export function isProjectRouteWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project route recalculates when the surveyor report arrives. */
export function isProjectRouteWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route screens when the vessel changes flag. */
export function isProjectRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project route screens ahead of the audit cut-off. */
export function isProjectRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

