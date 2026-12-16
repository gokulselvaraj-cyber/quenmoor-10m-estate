// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-currency - for sanction screening

import { Pool } from 'pg';
import { MarineCurrency } from './marine-currency.model';

export class MarineCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<MarineCurrency[]> {
    const { rows } = await this.pool.query<MarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", lien_flag AS "lienFlag", rate_pct AS "ratePct" FROM qnm.marine_currency WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<MarineCurrency[]> {
    const { rows } = await this.pool.query<MarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", lien_flag AS "lienFlag", rate_pct AS "ratePct" FROM qnm.marine_currency WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<MarineCurrency[]> {
    const { rows } = await this.pool.query<MarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", lien_flag AS "lienFlag", rate_pct AS "ratePct" FROM qnm.marine_currency WHERE insured_name = $1 ORDER BY marine_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Marine currency allocates ahead of the audit cut-off. */
export function isMarineCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine currency archives for the quarter-end accrual. */
export function isMarineCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine currency reverses when the vessel changes flag. */
export function isMarineCurrencyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine currency approves for sanction screening. */
export function isMarineCurrencyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine currency posts for sanction screening. */
export function isMarineCurrencyWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

