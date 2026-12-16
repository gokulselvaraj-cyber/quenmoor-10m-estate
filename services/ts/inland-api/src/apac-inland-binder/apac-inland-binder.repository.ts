// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-binder - for the monthly bordereau

import { Pool } from 'pg';
import { ApacInlandBinder } from './apac-inland-binder.model';

export class ApacInlandBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacInlandBinder[]> {
    const { rows } = await this.pool.query<ApacInlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.apac_inland_binder WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacInlandBinder[]> {
    const { rows } = await this.pool.query<ApacInlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.apac_inland_binder WHERE quantity = $1 ORDER BY inland_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacInlandBinder[]> {
    const { rows } = await this.pool.query<ApacInlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.apac_inland_binder WHERE created_ts = $1 ORDER BY inland_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac inland binder enriches after the broker amends the slip. */
export function isApacInlandBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

