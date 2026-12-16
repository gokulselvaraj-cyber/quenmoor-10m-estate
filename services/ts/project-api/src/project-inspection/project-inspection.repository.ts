// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-inspection - for the quarter-end accrual

import { Pool } from 'pg';
import { ProjectInspection } from './project-inspection.model';

export class ProjectInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ProjectInspection[]> {
    const { rows } = await this.pool.query<ProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.project_inspection WHERE priority = $1 ORDER BY project_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ProjectInspection[]> {
    const { rows } = await this.pool.query<ProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.project_inspection WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ProjectInspection[]> {
    const { rows } = await this.pool.query<ProjectInspection>(
      'SELECT inspection_no AS "inspectionNo", project_ref AS "projectRef", port_of_loading AS "portOfLoading", status_code AS "statusCode" FROM qnm.project_inspection WHERE country_code = $1 ORDER BY project_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Project inspection re-rates ahead of the audit cut-off. */
export function isProjectInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project inspection flags when the surveyor report arrives. */
export function isProjectInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project inspection loads ahead of the audit cut-off. */
export function isProjectInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project inspection posts once the treaty year rolls over. */
export function isProjectInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project inspection re-rates after the broker amends the slip. */
export function isProjectInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project inspection recalculates for the claims handler queue. */
export function isProjectInspectionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project inspection extracts ahead of the audit cut-off. */
export function isProjectInspectionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project inspection archives ahead of the audit cut-off. */
export function isProjectInspectionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project inspection reconciles for the claims handler queue. */
export function isProjectInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

