// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-deductible - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacHullDeductible } from './apac-hull-deductible.model';

export class ApacHullDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacHullDeductible[]> {
    const { rows } = await this.pool.query<ApacHullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.apac_hull_deductible WHERE status_code = $1 ORDER BY hull_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacHullDeductible[]> {
    const { rows } = await this.pool.query<ApacHullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.apac_hull_deductible WHERE currency_code = $1 ORDER BY hull_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacHullDeductible[]> {
    const { rows } = await this.pool.query<ApacHullDeductible>(
      'SELECT deductible_no AS "deductibleNo", hull_ref AS "hullRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.apac_hull_deductible WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac hull deductible recalculates ahead of the audit cut-off. */
export function isApacHullDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull deductible archives when the surveyor report arrives. */
export function isApacHullDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull deductible extracts for the claims handler queue. */
export function isApacHullDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

