// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-currency - for the nightly close

import { Pool } from 'pg';
import { EmeaMarineCurrency } from './emea-marine-currency.model';

export class EmeaMarineCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaMarineCurrency[]> {
    const { rows } = await this.pool.query<EmeaMarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_marine_currency WHERE container_count = $1 ORDER BY marine_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaMarineCurrency[]> {
    const { rows } = await this.pool.query<EmeaMarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_marine_currency WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaMarineCurrency[]> {
    const { rows } = await this.pool.query<EmeaMarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", country_code AS "countryCode", port_of_discharge AS "portOfDischarge" FROM qnm.emea_marine_currency WHERE remarks = $1 ORDER BY marine_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea marine currency reconciles so finance can reconcile. */
export function isEmeaMarineCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine currency extracts when the surveyor report arrives. */
export function isEmeaMarineCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

