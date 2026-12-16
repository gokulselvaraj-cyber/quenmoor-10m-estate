// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-limit - for the monthly bordereau

import { Pool } from 'pg';
import { ApacMarineLimit } from './apac-marine-limit.model';

export class ApacMarineLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacMarineLimit[]> {
    const { rows } = await this.pool.query<ApacMarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.apac_marine_limit WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacMarineLimit[]> {
    const { rows } = await this.pool.query<ApacMarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.apac_marine_limit WHERE created_by = $1 ORDER BY marine_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByLimitNo(limitNo: string): Promise<ApacMarineLimit[]> {
    const { rows } = await this.pool.query<ApacMarineLimit>(
      'SELECT limit_no AS "limitNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", tax_amount AS "taxAmount" FROM qnm.apac_marine_limit WHERE limit_no = $1 ORDER BY marine_ref LIMIT 500',
      [limitNo],
    );
    return rows;
  }

}

/** Apac marine limit approves for the claims handler queue. */
export function isApacMarineLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine limit reconciles after the broker amends the slip. */
export function isApacMarineLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine limit screens when the surveyor report arrives. */
export function isApacMarineLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine limit reconciles for the claims handler queue. */
export function isApacMarineLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

