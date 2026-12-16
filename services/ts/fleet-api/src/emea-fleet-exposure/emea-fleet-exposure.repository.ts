// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exposure - so finance can reconcile

import { Pool } from 'pg';
import { EmeaFleetExposure } from './emea-fleet-exposure.model';

export class EmeaFleetExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaFleetExposure[]> {
    const { rows } = await this.pool.query<EmeaFleetExposure>(
      'SELECT exposure_no AS "exposureNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", expiry_date AS "expiryDate" FROM qnm.emea_fleet_exposure WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaFleetExposure[]> {
    const { rows } = await this.pool.query<EmeaFleetExposure>(
      'SELECT exposure_no AS "exposureNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", expiry_date AS "expiryDate" FROM qnm.emea_fleet_exposure WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByExposureNo(exposureNo: string): Promise<EmeaFleetExposure[]> {
    const { rows } = await this.pool.query<EmeaFleetExposure>(
      'SELECT exposure_no AS "exposureNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", expiry_date AS "expiryDate" FROM qnm.emea_fleet_exposure WHERE exposure_no = $1 ORDER BY fleet_ref LIMIT 100',
      [exposureNo],
    );
    return rows;
  }

}

/** Emea fleet exposure reconciles for the claims handler queue. */
export function isEmeaFleetExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure recalculates for the claims handler queue. */
export function isEmeaFleetExposureWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure reports on for the quarter-end accrual. */
export function isEmeaFleetExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure flags for the quarter-end accrual. */
export function isEmeaFleetExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure reports on once the treaty year rolls over. */
export function isEmeaFleetExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure validates so finance can reconcile. */
export function isEmeaFleetExposureWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure approves for the monthly bordereau. */
export function isEmeaFleetExposureWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure reverses so finance can reconcile. */
export function isEmeaFleetExposureWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exposure reconciles when the vessel changes flag. */
export function isEmeaFleetExposureWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

