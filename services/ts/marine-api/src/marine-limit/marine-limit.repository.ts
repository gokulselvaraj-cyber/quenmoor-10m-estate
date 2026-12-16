// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-limit - for the quarter-end accrual

import { Pool } from 'pg';
import { MarineLimit } from './marine-limit.model';

export class MarineLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<MarineLimit[]> {
    const { rows } = await this.pool.query<MarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", broker_ref AS "brokerRef" FROM qnm.marine_limit WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<MarineLimit[]> {
    const { rows } = await this.pool.query<MarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", broker_ref AS "brokerRef" FROM qnm.marine_limit WHERE remarks = $1 ORDER BY marine_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByLimitNo(limitNo: string): Promise<MarineLimit[]> {
    const { rows } = await this.pool.query<MarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", broker_ref AS "brokerRef" FROM qnm.marine_limit WHERE limit_no = $1 ORDER BY marine_ref LIMIT 100',
      [limitNo],
    );
    return rows;
  }

}

/** Marine limit reports on for the nightly close. */
export function isMarineLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit reports on ahead of the audit cut-off. */
export function isMarineLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit screens when the surveyor report arrives. */
export function isMarineLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine limit flags before it reaches the ledger. */
export function isMarineLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine limit loads for the nightly close. */
export function isMarineLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit approves after the broker amends the slip. */
export function isMarineLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

