// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-voyage - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacHullVoyage } from './apac-hull-voyage.model';

export class ApacHullVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ApacHullVoyage[]> {
    const { rows } = await this.pool.query<ApacHullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.apac_hull_voyage WHERE line_count = $1 ORDER BY hull_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacHullVoyage[]> {
    const { rows } = await this.pool.query<ApacHullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.apac_hull_voyage WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByVoyageNo(voyageNo: string): Promise<ApacHullVoyage[]> {
    const { rows } = await this.pool.query<ApacHullVoyage>(
      'SELECT voyage_no AS "voyageNo", hull_ref AS "hullRef", net_amount AS "netAmount", status_code AS "statusCode" FROM qnm.apac_hull_voyage WHERE voyage_no = $1 ORDER BY hull_ref LIMIT 500',
      [voyageNo],
    );
    return rows;
  }

}

/** Apac hull voyage flags before it reaches the ledger. */
export function isApacHullVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage validates for the monthly bordereau. */
export function isApacHullVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage screens before it reaches the ledger. */
export function isApacHullVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage reconciles for the monthly bordereau. */
export function isApacHullVoyageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage archives for sanction screening. */
export function isApacHullVoyageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull voyage validates after the broker amends the slip. */
export function isApacHullVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage reverses when the vessel changes flag. */
export function isApacHullVoyageWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull voyage enriches after the broker amends the slip. */
export function isApacHullVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull voyage loads when the vessel changes flag. */
export function isApacHullVoyageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull voyage validates ahead of the audit cut-off. */
export function isApacHullVoyageWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull voyage re-rates once the treaty year rolls over. */
export function isApacHullVoyageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull voyage screens for the nightly close. */
export function isApacHullVoyageWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

