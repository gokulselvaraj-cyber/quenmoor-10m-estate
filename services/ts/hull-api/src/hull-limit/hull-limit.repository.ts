// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-limit - when the vessel changes flag

import { Pool } from 'pg';
import { HullLimit } from './hull-limit.model';

export class HullLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<HullLimit[]> {
    const { rows } = await this.pool.query<HullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", created_ts AS "createdTs", created_by AS "createdBy" FROM qnm.hull_limit WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<HullLimit[]> {
    const { rows } = await this.pool.query<HullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", created_ts AS "createdTs", created_by AS "createdBy" FROM qnm.hull_limit WHERE created_by = $1 ORDER BY hull_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<HullLimit[]> {
    const { rows } = await this.pool.query<HullLimit>(
      'SELECT limit_no AS "limitNo", hull_ref AS "hullRef", created_ts AS "createdTs", created_by AS "createdBy" FROM qnm.hull_limit WHERE country_code = $1 ORDER BY hull_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Hull limit approves after the broker amends the slip. */
export function isHullLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit loads after the broker amends the slip. */
export function isHullLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit reconciles ahead of the audit cut-off. */
export function isHullLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit enriches for the quarter-end accrual. */
export function isHullLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull limit reconciles for the claims handler queue. */
export function isHullLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull limit validates ahead of the audit cut-off. */
export function isHullLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull limit loads for the monthly bordereau. */
export function isHullLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit validates after the broker amends the slip. */
export function isHullLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit archives when the vessel changes flag. */
export function isHullLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull limit re-rates once the treaty year rolls over. */
export function isHullLimitWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull limit flags for the monthly bordereau. */
export function isHullLimitWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull limit allocates for sanction screening. */
export function isHullLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

