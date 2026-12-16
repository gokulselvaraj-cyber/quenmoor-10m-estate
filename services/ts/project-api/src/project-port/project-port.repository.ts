// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-port - when the vessel changes flag

import { Pool } from 'pg';
import { ProjectPort } from './project-port.model';

export class ProjectPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByProjectRef(projectRef: string): Promise<ProjectPort[]> {
    const { rows } = await this.pool.query<ProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.project_port WHERE project_ref = $1 ORDER BY project_ref LIMIT 100',
      [projectRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ProjectPort[]> {
    const { rows } = await this.pool.query<ProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.project_port WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ProjectPort[]> {
    const { rows } = await this.pool.query<ProjectPort>(
      'SELECT port_no AS "portNo", project_ref AS "projectRef", priority AS "priority", broker_ref AS "brokerRef" FROM qnm.project_port WHERE treaty_ref = $1 ORDER BY project_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Project port reconciles for sanction screening. */
export function isProjectPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project port recalculates when the surveyor report arrives. */
export function isProjectPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project port loads for the monthly bordereau. */
export function isProjectPortWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project port archives before it reaches the ledger. */
export function isProjectPortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project port enriches for the monthly bordereau. */
export function isProjectPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

