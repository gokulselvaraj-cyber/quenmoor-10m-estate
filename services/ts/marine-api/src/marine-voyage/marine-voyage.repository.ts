// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-voyage - for the monthly bordereau

import { Pool } from 'pg';
import { MarineVoyage } from './marine-voyage.model';

export class MarineVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<MarineVoyage[]> {
    const { rows } = await this.pool.query<MarineVoyage>(
      'SELECT voyage_no AS "voyageNo", marine_ref AS "marineRef", line_count AS "lineCount", country_code AS "countryCode" FROM qnm.marine_voyage WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<MarineVoyage[]> {
    const { rows } = await this.pool.query<MarineVoyage>(
      'SELECT voyage_no AS "voyageNo", marine_ref AS "marineRef", line_count AS "lineCount", country_code AS "countryCode" FROM qnm.marine_voyage WHERE country_code = $1 ORDER BY marine_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<MarineVoyage[]> {
    const { rows } = await this.pool.query<MarineVoyage>(
      'SELECT voyage_no AS "voyageNo", marine_ref AS "marineRef", line_count AS "lineCount", country_code AS "countryCode" FROM qnm.marine_voyage WHERE peril_code = $1 ORDER BY marine_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Marine voyage re-rates for the claims handler queue. */
export function isMarineVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine voyage loads when the vessel changes flag. */
export function isMarineVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine voyage recalculates for the quarter-end accrual. */
export function isMarineVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

