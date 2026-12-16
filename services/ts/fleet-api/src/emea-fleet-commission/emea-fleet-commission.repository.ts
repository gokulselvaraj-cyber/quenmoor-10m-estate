// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-commission - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaFleetCommission } from './emea-fleet-commission.model';

export class EmeaFleetCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaFleetCommission[]> {
    const { rows } = await this.pool.query<EmeaFleetCommission>(
      'SELECT commission_no AS "commissionNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.emea_fleet_commission WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaFleetCommission[]> {
    const { rows } = await this.pool.query<EmeaFleetCommission>(
      'SELECT commission_no AS "commissionNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.emea_fleet_commission WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaFleetCommission[]> {
    const { rows } = await this.pool.query<EmeaFleetCommission>(
      'SELECT commission_no AS "commissionNo", fleet_ref AS "fleetRef", gross_amount AS "grossAmount", priority AS "priority" FROM qnm.emea_fleet_commission WHERE updated_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea fleet commission flags for the monthly bordereau. */
export function isEmeaFleetCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet commission reconciles once the treaty year rolls over. */
export function isEmeaFleetCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet commission loads for the quarter-end accrual. */
export function isEmeaFleetCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet commission archives once the treaty year rolls over. */
export function isEmeaFleetCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet commission reports on for the nightly close. */
export function isEmeaFleetCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission validates when the surveyor report arrives. */
export function isEmeaFleetCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet commission archives after the broker amends the slip. */
export function isEmeaFleetCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet commission allocates for the monthly bordereau. */
export function isEmeaFleetCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

