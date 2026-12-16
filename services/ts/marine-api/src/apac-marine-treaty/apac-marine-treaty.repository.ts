// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-treaty - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacMarineTreaty } from './apac-marine-treaty.model';

export class ApacMarineTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacMarineTreaty[]> {
    const { rows } = await this.pool.query<ApacMarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", country_code AS "countryCode", peril_code AS "perilCode" FROM qnm.apac_marine_treaty WHERE status_code = $1 ORDER BY marine_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacMarineTreaty[]> {
    const { rows } = await this.pool.query<ApacMarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", country_code AS "countryCode", peril_code AS "perilCode" FROM qnm.apac_marine_treaty WHERE lien_flag = $1 ORDER BY marine_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacMarineTreaty[]> {
    const { rows } = await this.pool.query<ApacMarineTreaty>(
      'SELECT treaty_no AS "treatyNo", marine_ref AS "marineRef", country_code AS "countryCode", peril_code AS "perilCode" FROM qnm.apac_marine_treaty WHERE currency_code = $1 ORDER BY marine_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac marine treaty reports on when the surveyor report arrives. */
export function isApacMarineTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine treaty re-rates for the claims handler queue. */
export function isApacMarineTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine treaty archives before it reaches the ledger. */
export function isApacMarineTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine treaty screens when the vessel changes flag. */
export function isApacMarineTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

