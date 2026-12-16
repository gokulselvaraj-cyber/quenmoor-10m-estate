// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-binder - so finance can reconcile

import { Pool } from 'pg';
import { EmeaOffshoreBinder } from './emea-offshore-binder.model';

export class EmeaOffshoreBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaOffshoreBinder[]> {
    const { rows } = await this.pool.query<EmeaOffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", currency_code AS "currencyCode" FROM qnm.emea_offshore_binder WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaOffshoreBinder[]> {
    const { rows } = await this.pool.query<EmeaOffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", currency_code AS "currencyCode" FROM qnm.emea_offshore_binder WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaOffshoreBinder[]> {
    const { rows } = await this.pool.query<EmeaOffshoreBinder>(
      'SELECT binder_no AS "binderNo", offshore_ref AS "offshoreRef", reserve_amount AS "reserveAmount", currency_code AS "currencyCode" FROM qnm.emea_offshore_binder WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea offshore binder approves for sanction screening. */
export function isEmeaOffshoreBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore binder loads for the monthly bordereau. */
export function isEmeaOffshoreBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

