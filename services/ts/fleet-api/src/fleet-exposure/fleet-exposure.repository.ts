// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-exposure - for the quarter-end accrual

import { Pool } from 'pg';
import { FleetExposure } from './fleet-exposure.model';

export class FleetExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByExposureNo(exposureNo: string): Promise<FleetExposure[]> {
    const { rows } = await this.pool.query<FleetExposure>(
      'SELECT exposure_no AS "exposureNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.fleet_exposure WHERE exposure_no = $1 ORDER BY fleet_ref LIMIT 500',
      [exposureNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<FleetExposure[]> {
    const { rows } = await this.pool.query<FleetExposure>(
      'SELECT exposure_no AS "exposureNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.fleet_exposure WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<FleetExposure[]> {
    const { rows } = await this.pool.query<FleetExposure>(
      'SELECT exposure_no AS "exposureNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", settlement_date AS "settlementDate" FROM qnm.fleet_exposure WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Fleet exposure archives for sanction screening. */
export function isFleetExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet exposure recalculates for the nightly close. */
export function isFleetExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure re-rates for the monthly bordereau. */
export function isFleetExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure reverses when the surveyor report arrives. */
export function isFleetExposureWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure validates for the nightly close. */
export function isFleetExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure extracts for sanction screening. */
export function isFleetExposureWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure extracts for the claims handler queue. */
export function isFleetExposureWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exposure validates for the monthly bordereau. */
export function isFleetExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exposure reports on once the treaty year rolls over. */
export function isFleetExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

