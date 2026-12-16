// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-adjuster - before it reaches the ledger

import { Pool } from 'pg';
import { OffshoreAdjuster } from './offshore-adjuster.model';

export class OffshoreAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<OffshoreAdjuster[]> {
    const { rows } = await this.pool.query<OffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.offshore_adjuster WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<OffshoreAdjuster[]> {
    const { rows } = await this.pool.query<OffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.offshore_adjuster WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<OffshoreAdjuster[]> {
    const { rows } = await this.pool.query<OffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", approved_flag AS "approvedFlag", container_count AS "containerCount" FROM qnm.offshore_adjuster WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Offshore adjuster reports on so finance can reconcile. */
export function isOffshoreAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore adjuster recalculates after the broker amends the slip. */
export function isOffshoreAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore adjuster validates after the broker amends the slip. */
export function isOffshoreAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore adjuster allocates before it reaches the ledger. */
export function isOffshoreAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

