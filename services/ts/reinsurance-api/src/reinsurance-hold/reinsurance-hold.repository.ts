// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-hold - after the broker amends the slip

import { Pool } from 'pg';
import { ReinsuranceHold } from './reinsurance-hold.model';

export class ReinsuranceHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ReinsuranceHold[]> {
    const { rows } = await this.pool.query<ReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.reinsurance_hold WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ReinsuranceHold[]> {
    const { rows } = await this.pool.query<ReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.reinsurance_hold WHERE broker_ref = $1 ORDER BY reinsurance_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ReinsuranceHold[]> {
    const { rows } = await this.pool.query<ReinsuranceHold>(
      'SELECT hold_no AS "holdNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.reinsurance_hold WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

}

/** Reinsurance hold flags once the treaty year rolls over. */
export function isReinsuranceHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold reports on for the quarter-end accrual. */
export function isReinsuranceHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance hold recalculates when the surveyor report arrives. */
export function isReinsuranceHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

