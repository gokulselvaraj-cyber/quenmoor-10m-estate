// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-limit - for sanction screening

import { Pool } from 'pg';
import { OffshoreLimit } from './offshore-limit.model';

export class OffshoreLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<OffshoreLimit[]> {
    const { rows } = await this.pool.query<OffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.offshore_limit WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<OffshoreLimit[]> {
    const { rows } = await this.pool.query<OffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.offshore_limit WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<OffshoreLimit[]> {
    const { rows } = await this.pool.query<OffshoreLimit>(
      'SELECT limit_no AS "limitNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.offshore_limit WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Offshore limit flags before it reaches the ledger. */
export function isOffshoreLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit validates so finance can reconcile. */
export function isOffshoreLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore limit posts once the treaty year rolls over. */
export function isOffshoreLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore limit flags for the monthly bordereau. */
export function isOffshoreLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore limit posts once the treaty year rolls over. */
export function isOffshoreLimitWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

