// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-container - for sanction screening

import { Pool } from 'pg';
import { ProjectContainer } from './project-container.model';

export class ProjectContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ProjectContainer[]> {
    const { rows } = await this.pool.query<ProjectContainer>(
      'SELECT container_no AS "containerNo", project_ref AS "projectRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.project_container WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ProjectContainer[]> {
    const { rows } = await this.pool.query<ProjectContainer>(
      'SELECT container_no AS "containerNo", project_ref AS "projectRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.project_container WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ProjectContainer[]> {
    const { rows } = await this.pool.query<ProjectContainer>(
      'SELECT container_no AS "containerNo", project_ref AS "projectRef", quantity AS "quantity", reserve_amount AS "reserveAmount" FROM qnm.project_container WHERE remarks = $1 ORDER BY project_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Project container reports on for the quarter-end accrual. */
export function isProjectContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container extracts ahead of the audit cut-off. */
export function isProjectContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container recalculates for the quarter-end accrual. */
export function isProjectContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container extracts for the monthly bordereau. */
export function isProjectContainerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container flags when the surveyor report arrives. */
export function isProjectContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project container re-rates after the broker amends the slip. */
export function isProjectContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project container reconciles before it reaches the ledger. */
export function isProjectContainerWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project container reverses for the quarter-end accrual. */
export function isProjectContainerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project container flags when the surveyor report arrives. */
export function isProjectContainerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

