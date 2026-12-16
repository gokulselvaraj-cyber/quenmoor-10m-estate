// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-excess - before it reaches the ledger

import { Pool } from 'pg';
import { TransitExcess } from './transit-excess.model';

export class TransitExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByExcessNo(excessNo: string): Promise<TransitExcess[]> {
    const { rows } = await this.pool.query<TransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.transit_excess WHERE excess_no = $1 ORDER BY transit_ref LIMIT 500',
      [excessNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<TransitExcess[]> {
    const { rows } = await this.pool.query<TransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.transit_excess WHERE insured_name = $1 ORDER BY transit_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<TransitExcess[]> {
    const { rows } = await this.pool.query<TransitExcess>(
      'SELECT excess_no AS "excessNo", transit_ref AS "transitRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.transit_excess WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Transit excess reconciles when the surveyor report arrives. */
export function isTransitExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit excess reports on for the monthly bordereau. */
export function isTransitExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

