// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-peril - for the quarter-end accrual

import { Pool } from 'pg';
import { HullPeril } from './hull-peril.model';

export class HullPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilNo(perilNo: string): Promise<HullPeril[]> {
    const { rows } = await this.pool.query<HullPeril>(
      'SELECT peril_no AS "perilNo", hull_ref AS "hullRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.hull_peril WHERE peril_no = $1 ORDER BY hull_ref LIMIT 100',
      [perilNo],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<HullPeril[]> {
    const { rows } = await this.pool.query<HullPeril>(
      'SELECT peril_no AS "perilNo", hull_ref AS "hullRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.hull_peril WHERE quantity = $1 ORDER BY hull_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<HullPeril[]> {
    const { rows } = await this.pool.query<HullPeril>(
      'SELECT peril_no AS "perilNo", hull_ref AS "hullRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.hull_peril WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Hull peril approves for sanction screening. */
export function isHullPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull peril allocates after the broker amends the slip. */
export function isHullPerilWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull peril enriches when the surveyor report arrives. */
export function isHullPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull peril screens for the monthly bordereau. */
export function isHullPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

