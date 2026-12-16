// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-recovery - before it reaches the ledger

import { Pool } from 'pg';
import { ProjectRecovery } from './project-recovery.model';

export class ProjectRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ProjectRecovery[]> {
    const { rows } = await this.pool.query<ProjectRecovery>(
      'SELECT recovery_no AS "recoveryNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.project_recovery WHERE effective_date = $1 ORDER BY project_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ProjectRecovery[]> {
    const { rows } = await this.pool.query<ProjectRecovery>(
      'SELECT recovery_no AS "recoveryNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.project_recovery WHERE priority = $1 ORDER BY project_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ProjectRecovery[]> {
    const { rows } = await this.pool.query<ProjectRecovery>(
      'SELECT recovery_no AS "recoveryNo", project_ref AS "projectRef", surveyor_ref AS "surveyorRef", priority AS "priority" FROM qnm.project_recovery WHERE net_amount = $1 ORDER BY project_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Project recovery posts when the vessel changes flag. */
export function isProjectRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

