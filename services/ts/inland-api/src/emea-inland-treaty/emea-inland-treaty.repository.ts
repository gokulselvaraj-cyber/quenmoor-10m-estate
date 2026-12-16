// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-treaty - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaInlandTreaty } from './emea-inland-treaty.model';

export class EmeaInlandTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaInlandTreaty[]> {
    const { rows } = await this.pool.query<EmeaInlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.emea_inland_treaty WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaInlandTreaty[]> {
    const { rows } = await this.pool.query<EmeaInlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.emea_inland_treaty WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaInlandTreaty[]> {
    const { rows } = await this.pool.query<EmeaInlandTreaty>(
      'SELECT treaty_no AS "treatyNo", inland_ref AS "inlandRef", status_code AS "statusCode", country_code AS "countryCode" FROM qnm.emea_inland_treaty WHERE country_code = $1 ORDER BY inland_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Emea inland treaty recalculates for the claims handler queue. */
export function isEmeaInlandTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty archives once the treaty year rolls over. */
export function isEmeaInlandTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty archives for sanction screening. */
export function isEmeaInlandTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty recalculates after the broker amends the slip. */
export function isEmeaInlandTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland treaty screens when the vessel changes flag. */
export function isEmeaInlandTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty archives when the surveyor report arrives. */
export function isEmeaInlandTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland treaty flags so finance can reconcile. */
export function isEmeaInlandTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

