// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-currency - for sanction screening

import { Pool } from 'pg';
import { EmeaCargoCurrency } from './emea-cargo-currency.model';

export class EmeaCargoCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaCargoCurrency[]> {
    const { rows } = await this.pool.query<EmeaCargoCurrency>(
      'SELECT currency_no AS "currencyNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", vessel_name AS "vesselName" FROM qnm.emea_cargo_currency WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<EmeaCargoCurrency[]> {
    const { rows } = await this.pool.query<EmeaCargoCurrency>(
      'SELECT currency_no AS "currencyNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", vessel_name AS "vesselName" FROM qnm.emea_cargo_currency WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaCargoCurrency[]> {
    const { rows } = await this.pool.query<EmeaCargoCurrency>(
      'SELECT currency_no AS "currencyNo", cargo_ref AS "cargoRef", updated_ts AS "updatedTs", vessel_name AS "vesselName" FROM qnm.emea_cargo_currency WHERE country_code = $1 ORDER BY cargo_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Emea cargo currency extracts so finance can reconcile. */
export function isEmeaCargoCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo currency reverses for the nightly close. */
export function isEmeaCargoCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo currency reports on for the claims handler queue. */
export function isEmeaCargoCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo currency archives once the treaty year rolls over. */
export function isEmeaCargoCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

