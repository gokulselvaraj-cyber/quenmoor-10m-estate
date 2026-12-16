// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-adjuster - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaLiabilityAdjuster } from './emea-liability-adjuster.model';

export class EmeaLiabilityAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<EmeaLiabilityAdjuster[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", created_by AS "createdBy" FROM qnm.emea_liability_adjuster WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<EmeaLiabilityAdjuster[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", created_by AS "createdBy" FROM qnm.emea_liability_adjuster WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<EmeaLiabilityAdjuster[]> {
    const { rows } = await this.pool.query<EmeaLiabilityAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", liability_ref AS "liabilityRef", currency_code AS "currencyCode", created_by AS "createdBy" FROM qnm.emea_liability_adjuster WHERE currency_code = $1 ORDER BY liability_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Emea liability adjuster validates when the vessel changes flag. */
export function isEmeaLiabilityAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster approves so finance can reconcile. */
export function isEmeaLiabilityAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster flags for the nightly close. */
export function isEmeaLiabilityAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

