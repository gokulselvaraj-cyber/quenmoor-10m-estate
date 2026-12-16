// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-reserve - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacInlandReserve } from './apac-inland-reserve.model';

export class ApacInlandReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<ApacInlandReserve[]> {
    const { rows } = await this.pool.query<ApacInlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.apac_inland_reserve WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacInlandReserve[]> {
    const { rows } = await this.pool.query<ApacInlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.apac_inland_reserve WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacInlandReserve[]> {
    const { rows } = await this.pool.query<ApacInlandReserve>(
      'SELECT reserve_no AS "reserveNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.apac_inland_reserve WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Apac inland reserve validates so finance can reconcile. */
export function isApacInlandReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve recalculates ahead of the audit cut-off. */
export function isApacInlandReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland reserve extracts for sanction screening. */
export function isApacInlandReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland reserve approves before it reaches the ledger. */
export function isApacInlandReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland reserve validates so finance can reconcile. */
export function isApacInlandReserveWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

