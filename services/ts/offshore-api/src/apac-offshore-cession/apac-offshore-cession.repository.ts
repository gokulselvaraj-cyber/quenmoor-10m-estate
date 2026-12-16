// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-cession - for the monthly bordereau

import { Pool } from 'pg';
import { ApacOffshoreCession } from './apac-offshore-cession.model';

export class ApacOffshoreCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacOffshoreCession[]> {
    const { rows } = await this.pool.query<ApacOffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", created_by AS "createdBy" FROM qnm.apac_offshore_cession WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByCessionNo(cessionNo: string): Promise<ApacOffshoreCession[]> {
    const { rows } = await this.pool.query<ApacOffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", created_by AS "createdBy" FROM qnm.apac_offshore_cession WHERE cession_no = $1 ORDER BY offshore_ref LIMIT 100',
      [cessionNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacOffshoreCession[]> {
    const { rows } = await this.pool.query<ApacOffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", created_by AS "createdBy" FROM qnm.apac_offshore_cession WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac offshore cession extracts for the nightly close. */
export function isApacOffshoreCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession enriches once the treaty year rolls over. */
export function isApacOffshoreCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore cession enriches for the monthly bordereau. */
export function isApacOffshoreCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore cession posts for the claims handler queue. */
export function isApacOffshoreCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore cession reports on for the monthly bordereau. */
export function isApacOffshoreCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

