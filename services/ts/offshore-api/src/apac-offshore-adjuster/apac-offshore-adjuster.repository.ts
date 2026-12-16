// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-adjuster - so finance can reconcile

import { Pool } from 'pg';
import { ApacOffshoreAdjuster } from './apac-offshore-adjuster.model';

export class ApacOffshoreAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacOffshoreAdjuster[]> {
    const { rows } = await this.pool.query<ApacOffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.apac_offshore_adjuster WHERE status_code = $1 ORDER BY offshore_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacOffshoreAdjuster[]> {
    const { rows } = await this.pool.query<ApacOffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.apac_offshore_adjuster WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacOffshoreAdjuster[]> {
    const { rows } = await this.pool.query<ApacOffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.apac_offshore_adjuster WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac offshore adjuster archives so finance can reconcile. */
export function isApacOffshoreAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster enriches before it reaches the ledger. */
export function isApacOffshoreAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster reconciles for the nightly close. */
export function isApacOffshoreAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster flags for the monthly bordereau. */
export function isApacOffshoreAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster flags for sanction screening. */
export function isApacOffshoreAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster reconciles when the surveyor report arrives. */
export function isApacOffshoreAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster enriches before it reaches the ledger. */
export function isApacOffshoreAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster screens for sanction screening. */
export function isApacOffshoreAdjusterWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

