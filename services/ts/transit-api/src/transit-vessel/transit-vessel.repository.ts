// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-vessel - before it reaches the ledger

import { Pool } from 'pg';
import { TransitVessel } from './transit-vessel.model';

export class TransitVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<TransitVessel[]> {
    const { rows } = await this.pool.query<TransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.transit_vessel WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<TransitVessel[]> {
    const { rows } = await this.pool.query<TransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.transit_vessel WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<TransitVessel[]> {
    const { rows } = await this.pool.query<TransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", country_code AS "countryCode" FROM qnm.transit_vessel WHERE peril_code = $1 ORDER BY transit_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Transit vessel screens so finance can reconcile. */
export function isTransitVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit vessel allocates so finance can reconcile. */
export function isTransitVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit vessel allocates for the monthly bordereau. */
export function isTransitVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit vessel reports on once the treaty year rolls over. */
export function isTransitVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit vessel validates after the broker amends the slip. */
export function isTransitVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

