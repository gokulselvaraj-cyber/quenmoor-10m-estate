// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-cession - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshoreCession } from './emea-offshore-cession.model';

export class EmeaOffshoreCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<EmeaOffshoreCession[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.emea_offshore_cession WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaOffshoreCession[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.emea_offshore_cession WHERE expiry_date = $1 ORDER BY offshore_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaOffshoreCession[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCession>(
      'SELECT cession_no AS "cessionNo", offshore_ref AS "offshoreRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.emea_offshore_cession WHERE reserve_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea offshore cession allocates for the quarter-end accrual. */
export function isEmeaOffshoreCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore cession allocates after the broker amends the slip. */
export function isEmeaOffshoreCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore cession archives so finance can reconcile. */
export function isEmeaOffshoreCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

