// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-exposure - for sanction screening

import { Pool } from 'pg';
import { ApacOffshoreExposure } from './apac-offshore-exposure.model';

export class ApacOffshoreExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacOffshoreExposure[]> {
    const { rows } = await this.pool.query<ApacOffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", rate_pct AS "ratePct" FROM qnm.apac_offshore_exposure WHERE approved_flag = $1 ORDER BY offshore_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacOffshoreExposure[]> {
    const { rows } = await this.pool.query<ApacOffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", rate_pct AS "ratePct" FROM qnm.apac_offshore_exposure WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacOffshoreExposure[]> {
    const { rows } = await this.pool.query<ApacOffshoreExposure>(
      'SELECT exposure_no AS "exposureNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", rate_pct AS "ratePct" FROM qnm.apac_offshore_exposure WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Apac offshore exposure re-rates after the broker amends the slip. */
export function isApacOffshoreExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure allocates when the vessel changes flag. */
export function isApacOffshoreExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure allocates for the nightly close. */
export function isApacOffshoreExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure reverses so finance can reconcile. */
export function isApacOffshoreExposureWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure reconciles so finance can reconcile. */
export function isApacOffshoreExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure enriches for the claims handler queue. */
export function isApacOffshoreExposureWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure approves for the monthly bordereau. */
export function isApacOffshoreExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure approves after the broker amends the slip. */
export function isApacOffshoreExposureWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore exposure reconciles once the treaty year rolls over. */
export function isApacOffshoreExposureWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

