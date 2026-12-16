// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-voyage - for the nightly close

import { Pool } from 'pg';
import { ApacInlandVoyage } from './apac-inland-voyage.model';

export class ApacInlandVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacInlandVoyage[]> {
    const { rows } = await this.pool.query<ApacInlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.apac_inland_voyage WHERE country_code = $1 ORDER BY inland_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacInlandVoyage[]> {
    const { rows } = await this.pool.query<ApacInlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.apac_inland_voyage WHERE cargo_class = $1 ORDER BY inland_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacInlandVoyage[]> {
    const { rows } = await this.pool.query<ApacInlandVoyage>(
      'SELECT voyage_no AS "voyageNo", inland_ref AS "inlandRef", country_code AS "countryCode", treaty_ref AS "treatyRef" FROM qnm.apac_inland_voyage WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Apac inland voyage allocates so finance can reconcile. */
export function isApacInlandVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

