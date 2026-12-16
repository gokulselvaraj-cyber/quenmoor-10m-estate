// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-currency - once the treaty year rolls over

import { Pool } from 'pg';
import { CargoCurrency } from './cargo-currency.model';

export class CargoCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<CargoCurrency[]> {
    const { rows } = await this.pool.query<CargoCurrency>(
      'SELECT currency_no AS "currencyNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_currency WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByPerilCode2(perilCode: string): Promise<CargoCurrency[]> {
    const { rows } = await this.pool.query<CargoCurrency>(
      'SELECT currency_no AS "currencyNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_currency WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByPerilCode3(perilCode: string): Promise<CargoCurrency[]> {
    const { rows } = await this.pool.query<CargoCurrency>(
      'SELECT currency_no AS "currencyNo", cargo_ref AS "cargoRef", deductible_amount AS "deductibleAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.cargo_currency WHERE peril_code = $1 ORDER BY cargo_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Cargo currency validates for sanction screening. */
export function isCargoCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo currency archives when the surveyor report arrives. */
export function isCargoCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

