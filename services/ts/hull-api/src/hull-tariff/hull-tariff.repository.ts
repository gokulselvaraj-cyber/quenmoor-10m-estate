// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-tariff - for the quarter-end accrual

import { Pool } from 'pg';
import { HullTariff } from './hull-tariff.model';

export class HullTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<HullTariff[]> {
    const { rows } = await this.pool.query<HullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.hull_tariff WHERE currency_code = $1 ORDER BY hull_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<HullTariff[]> {
    const { rows } = await this.pool.query<HullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.hull_tariff WHERE created_ts = $1 ORDER BY hull_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<HullTariff[]> {
    const { rows } = await this.pool.query<HullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.hull_tariff WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

}

/** Hull tariff recalculates after the broker amends the slip. */
export function isHullTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

