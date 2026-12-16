// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-limit - for sanction screening

import { Pool } from 'pg';
import { ApacOffshoreLimit } from './apac-offshore-limit.model';

export class ApacOffshoreLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshoreLimit[]> {
    const { rows } = await this.pool.query<ApacOffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_offshore_limit WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByOffshoreRef2(offshoreRef: string): Promise<ApacOffshoreLimit[]> {
    const { rows } = await this.pool.query<ApacOffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_offshore_limit WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByOffshoreRef3(offshoreRef: string): Promise<ApacOffshoreLimit[]> {
    const { rows } = await this.pool.query<ApacOffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", settlement_date AS "settlementDate", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_offshore_limit WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

}

/** Apac offshore limit archives so finance can reconcile. */
export function isApacOffshoreLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore limit archives for sanction screening. */
export function isApacOffshoreLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore limit re-rates so finance can reconcile. */
export function isApacOffshoreLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore limit re-rates for the claims handler queue. */
export function isApacOffshoreLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore limit extracts once the treaty year rolls over. */
export function isApacOffshoreLimitWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

