// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-currency - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshoreCurrency } from './emea-offshore-currency.model';

export class EmeaOffshoreCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaOffshoreCurrency[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", contact_email AS "contactEmail", reserve_amount AS "reserveAmount" FROM qnm.emea_offshore_currency WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaOffshoreCurrency[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", contact_email AS "contactEmail", reserve_amount AS "reserveAmount" FROM qnm.emea_offshore_currency WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaOffshoreCurrency[]> {
    const { rows } = await this.pool.query<EmeaOffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", contact_email AS "contactEmail", reserve_amount AS "reserveAmount" FROM qnm.emea_offshore_currency WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea offshore currency re-rates for the claims handler queue. */
export function isEmeaOffshoreCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore currency posts when the vessel changes flag. */
export function isEmeaOffshoreCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore currency posts for the nightly close. */
export function isEmeaOffshoreCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

