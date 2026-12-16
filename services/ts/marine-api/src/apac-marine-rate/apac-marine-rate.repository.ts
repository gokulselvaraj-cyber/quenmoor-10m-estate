// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-rate - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacMarineRate } from './apac-marine-rate.model';

export class ApacMarineRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<ApacMarineRate[]> {
    const { rows } = await this.pool.query<ApacMarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.apac_marine_rate WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacMarineRate[]> {
    const { rows } = await this.pool.query<ApacMarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.apac_marine_rate WHERE country_code = $1 ORDER BY marine_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacMarineRate[]> {
    const { rows } = await this.pool.query<ApacMarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", country_code AS "countryCode" FROM qnm.apac_marine_rate WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac marine rate posts when the surveyor report arrives. */
export function isApacMarineRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine rate flags for sanction screening. */
export function isApacMarineRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

