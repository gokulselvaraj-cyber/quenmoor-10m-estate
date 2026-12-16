// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-adjuster - before it reaches the ledger

import { Pool } from 'pg';
import { ApacProjectAdjuster } from './apac-project-adjuster.model';

export class ApacProjectAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacProjectAdjuster[]> {
    const { rows } = await this.pool.query<ApacProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", updated_ts AS "updatedTs", created_by AS "createdBy" FROM qnm.apac_project_adjuster WHERE created_by = $1 ORDER BY project_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacProjectAdjuster[]> {
    const { rows } = await this.pool.query<ApacProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", updated_ts AS "updatedTs", created_by AS "createdBy" FROM qnm.apac_project_adjuster WHERE updated_ts = $1 ORDER BY project_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacProjectAdjuster[]> {
    const { rows } = await this.pool.query<ApacProjectAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", project_ref AS "projectRef", updated_ts AS "updatedTs", created_by AS "createdBy" FROM qnm.apac_project_adjuster WHERE broker_ref = $1 ORDER BY project_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac project adjuster loads for the claims handler queue. */
export function isApacProjectAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project adjuster extracts for the quarter-end accrual. */
export function isApacProjectAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project adjuster recalculates for the nightly close. */
export function isApacProjectAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project adjuster approves for the quarter-end accrual. */
export function isApacProjectAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project adjuster loads for the nightly close. */
export function isApacProjectAdjusterWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project adjuster screens when the surveyor report arrives. */
export function isApacProjectAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

