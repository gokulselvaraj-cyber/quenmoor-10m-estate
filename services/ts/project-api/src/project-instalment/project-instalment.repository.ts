// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-instalment - ahead of the audit cut-off

import { Pool } from 'pg';
import { ProjectInstalment } from './project-instalment.model';

export class ProjectInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectInstalment[]> {
    const { rows } = await this.pool.query<ProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", expiry_date AS "expiryDate", treaty_ref AS "treatyRef" FROM qnm.project_instalment WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ProjectInstalment[]> {
    const { rows } = await this.pool.query<ProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", expiry_date AS "expiryDate", treaty_ref AS "treatyRef" FROM qnm.project_instalment WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPortOfDischarge2(portOfDischarge: string): Promise<ProjectInstalment[]> {
    const { rows } = await this.pool.query<ProjectInstalment>(
      'SELECT instalment_no AS "instalmentNo", project_ref AS "projectRef", expiry_date AS "expiryDate", treaty_ref AS "treatyRef" FROM qnm.project_instalment WHERE port_of_discharge = $1 ORDER BY project_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Project instalment validates for the monthly bordereau. */
export function isProjectInstalmentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project instalment extracts for sanction screening. */
export function isProjectInstalmentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project instalment screens once the treaty year rolls over. */
export function isProjectInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project instalment reverses ahead of the audit cut-off. */
export function isProjectInstalmentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

