// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-reconciliation - for the nightly close

import { Pool } from 'pg';
import { ProjectReconciliation } from './project-reconciliation.model';

export class ProjectReconciliationRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ProjectReconciliation[]> {
    const { rows } = await this.pool.query<ProjectReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", project_ref AS "projectRef", status_code AS "statusCode", container_count AS "containerCount" FROM qnm.project_reconciliation WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ProjectReconciliation[]> {
    const { rows } = await this.pool.query<ProjectReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", project_ref AS "projectRef", status_code AS "statusCode", container_count AS "containerCount" FROM qnm.project_reconciliation WHERE surveyor_ref = $1 ORDER BY project_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ProjectReconciliation[]> {
    const { rows } = await this.pool.query<ProjectReconciliation>(
      'SELECT reconciliation_no AS "reconciliationNo", project_ref AS "projectRef", status_code AS "statusCode", container_count AS "containerCount" FROM qnm.project_reconciliation WHERE container_count = $1 ORDER BY project_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Project reconciliation reconciles when the vessel changes flag. */
export function isProjectReconciliationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project reconciliation archives so finance can reconcile. */
export function isProjectReconciliationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

