// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-limit - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshoreLimit } from './emea-offshore-limit.model';

export class EmeaOffshoreLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaOffshoreLimit[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", status_code AS "statusCode" FROM qnm.emea_offshore_limit WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaOffshoreLimit[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", status_code AS "statusCode" FROM qnm.emea_offshore_limit WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByLimitNo(limitNo: string): Promise<EmeaOffshoreLimit[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", status_code AS "statusCode" FROM qnm.emea_offshore_limit WHERE limit_no = $1 ORDER BY offshore_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

}

/** Emea offshore limit recalculates before it reaches the ledger. */
export function isEmeaOffshoreLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit recalculates for the nightly close. */
export function isEmeaOffshoreLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit reconciles for the quarter-end accrual. */
export function isEmeaOffshoreLimitWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit archives once the treaty year rolls over. */
export function isEmeaOffshoreLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore limit loads for the quarter-end accrual. */
export function isEmeaOffshoreLimitWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore limit recalculates so finance can reconcile. */
export function isEmeaOffshoreLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit enriches for the monthly bordereau. */
export function isEmeaOffshoreLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit flags after the broker amends the slip. */
export function isEmeaOffshoreLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit screens for the nightly close. */
export function isEmeaOffshoreLimitWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore limit enriches when the surveyor report arrives. */
export function isEmeaOffshoreLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore limit allocates for sanction screening. */
export function isEmeaOffshoreLimitWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

