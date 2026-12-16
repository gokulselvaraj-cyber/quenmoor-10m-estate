// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-statement - before it reaches the ledger

import { Pool } from 'pg';
import { ProjectStatement } from './project-statement.model';

export class ProjectStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ProjectStatement[]> {
    const { rows } = await this.pool.query<ProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", line_count AS "lineCount", port_of_loading AS "portOfLoading" FROM qnm.project_statement WHERE expiry_date = $1 ORDER BY project_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ProjectStatement[]> {
    const { rows } = await this.pool.query<ProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", line_count AS "lineCount", port_of_loading AS "portOfLoading" FROM qnm.project_statement WHERE vessel_name = $1 ORDER BY project_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ProjectStatement[]> {
    const { rows } = await this.pool.query<ProjectStatement>(
      'SELECT statement_no AS "statementNo", project_ref AS "projectRef", line_count AS "lineCount", port_of_loading AS "portOfLoading" FROM qnm.project_statement WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Project statement reconciles after the broker amends the slip. */
export function isProjectStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project statement allocates so finance can reconcile. */
export function isProjectStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement reconciles for the quarter-end accrual. */
export function isProjectStatementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement screens for the nightly close. */
export function isProjectStatementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement reverses for the monthly bordereau. */
export function isProjectStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement allocates for the nightly close. */
export function isProjectStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement enriches before it reaches the ledger. */
export function isProjectStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement recalculates for the claims handler queue. */
export function isProjectStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project statement archives before it reaches the ledger. */
export function isProjectStatementWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement reverses for the monthly bordereau. */
export function isProjectStatementWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project statement reconciles after the broker amends the slip. */
export function isProjectStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

