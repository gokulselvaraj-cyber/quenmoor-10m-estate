// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-carrier - when the vessel changes flag

import { Pool } from 'pg';
import { ApacHullCarrier } from './apac-hull-carrier.model';

export class ApacHullCarrierRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<ApacHullCarrier[]> {
    const { rows } = await this.pool.query<ApacHullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", country_code AS "countryCode", status_code AS "statusCode" FROM qnm.apac_hull_carrier WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<ApacHullCarrier[]> {
    const { rows } = await this.pool.query<ApacHullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", country_code AS "countryCode", status_code AS "statusCode" FROM qnm.apac_hull_carrier WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacHullCarrier[]> {
    const { rows } = await this.pool.query<ApacHullCarrier>(
      'SELECT carrier_no AS "carrierNo", hull_ref AS "hullRef", country_code AS "countryCode", status_code AS "statusCode" FROM qnm.apac_hull_carrier WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Apac hull carrier archives once the treaty year rolls over. */
export function isApacHullCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull carrier reverses after the broker amends the slip. */
export function isApacHullCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull carrier reports on so finance can reconcile. */
export function isApacHullCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

