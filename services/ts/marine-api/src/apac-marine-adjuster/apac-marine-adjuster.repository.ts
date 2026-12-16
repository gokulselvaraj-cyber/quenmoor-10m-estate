// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-adjuster - for the monthly bordereau

import { Pool } from 'pg';
import { ApacMarineAdjuster } from './apac-marine-adjuster.model';

export class ApacMarineAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacMarineAdjuster[]> {
    const { rows } = await this.pool.query<ApacMarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", port_of_loading AS "portOfLoading" FROM qnm.apac_marine_adjuster WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacMarineAdjuster[]> {
    const { rows } = await this.pool.query<ApacMarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", port_of_loading AS "portOfLoading" FROM qnm.apac_marine_adjuster WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacMarineAdjuster[]> {
    const { rows } = await this.pool.query<ApacMarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", port_of_loading AS "portOfLoading" FROM qnm.apac_marine_adjuster WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac marine adjuster re-rates once the treaty year rolls over. */
export function isApacMarineAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster validates after the broker amends the slip. */
export function isApacMarineAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster allocates after the broker amends the slip. */
export function isApacMarineAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster screens for the nightly close. */
export function isApacMarineAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster archives when the vessel changes flag. */
export function isApacMarineAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster reverses for sanction screening. */
export function isApacMarineAdjusterWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster recalculates for sanction screening. */
export function isApacMarineAdjusterWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine adjuster approves before it reaches the ledger. */
export function isApacMarineAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

