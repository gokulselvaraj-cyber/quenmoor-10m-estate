// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-excess - for sanction screening

import { Pool } from 'pg';
import { ApacFleetExcess } from './apac-fleet-excess.model';

export class ApacFleetExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<ApacFleetExcess[]> {
    const { rows } = await this.pool.query<ApacFleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", country_code AS "countryCode" FROM qnm.apac_fleet_excess WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ApacFleetExcess[]> {
    const { rows } = await this.pool.query<ApacFleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", country_code AS "countryCode" FROM qnm.apac_fleet_excess WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacFleetExcess[]> {
    const { rows } = await this.pool.query<ApacFleetExcess>(
      'SELECT excess_no AS "excessNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", country_code AS "countryCode" FROM qnm.apac_fleet_excess WHERE country_code = $1 ORDER BY fleet_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Apac fleet excess allocates for the monthly bordereau. */
export function isApacFleetExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet excess archives for the claims handler queue. */
export function isApacFleetExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess loads for the nightly close. */
export function isApacFleetExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess allocates when the vessel changes flag. */
export function isApacFleetExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess reports on so finance can reconcile. */
export function isApacFleetExcessWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet excess recalculates for the quarter-end accrual. */
export function isApacFleetExcessWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet excess recalculates for the claims handler queue. */
export function isApacFleetExcessWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet excess validates after the broker amends the slip. */
export function isApacFleetExcessWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet excess archives for the nightly close. */
export function isApacFleetExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

