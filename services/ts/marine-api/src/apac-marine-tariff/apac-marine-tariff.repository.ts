// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-tariff - so finance can reconcile

import { Pool } from 'pg';
import { ApacMarineTariff } from './apac-marine-tariff.model';

export class ApacMarineTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacMarineTariff[]> {
    const { rows } = await this.pool.query<ApacMarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", quantity AS "quantity" FROM qnm.apac_marine_tariff WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacMarineTariff[]> {
    const { rows } = await this.pool.query<ApacMarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", quantity AS "quantity" FROM qnm.apac_marine_tariff WHERE status_code = $1 ORDER BY marine_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacMarineTariff[]> {
    const { rows } = await this.pool.query<ApacMarineTariff>(
      'SELECT tariff_no AS "tariffNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", quantity AS "quantity" FROM qnm.apac_marine_tariff WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac marine tariff screens ahead of the audit cut-off. */
export function isApacMarineTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine tariff archives after the broker amends the slip. */
export function isApacMarineTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine tariff recalculates ahead of the audit cut-off. */
export function isApacMarineTariffWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine tariff loads for the nightly close. */
export function isApacMarineTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

