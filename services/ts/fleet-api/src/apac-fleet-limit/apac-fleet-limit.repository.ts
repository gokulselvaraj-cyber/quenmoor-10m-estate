// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-limit - for sanction screening

import { Pool } from 'pg';
import { ApacFleetLimit } from './apac-fleet-limit.model';

export class ApacFleetLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<ApacFleetLimit[]> {
    const { rows } = await this.pool.query<ApacFleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", quantity AS "quantity", port_of_loading AS "portOfLoading" FROM qnm.apac_fleet_limit WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacFleetLimit[]> {
    const { rows } = await this.pool.query<ApacFleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", quantity AS "quantity", port_of_loading AS "portOfLoading" FROM qnm.apac_fleet_limit WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ApacFleetLimit[]> {
    const { rows } = await this.pool.query<ApacFleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", quantity AS "quantity", port_of_loading AS "portOfLoading" FROM qnm.apac_fleet_limit WHERE lien_flag = $1 ORDER BY fleet_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Apac fleet limit loads for the monthly bordereau. */
export function isApacFleetLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit reports on for the claims handler queue. */
export function isApacFleetLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit validates before it reaches the ledger. */
export function isApacFleetLimitWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet limit posts for the nightly close. */
export function isApacFleetLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit loads when the surveyor report arrives. */
export function isApacFleetLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet limit recalculates before it reaches the ledger. */
export function isApacFleetLimitWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

