// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-port - for the claims handler queue

import { Pool } from 'pg';
import { FleetPort } from './fleet-port.model';

export class FleetPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<FleetPort[]> {
    const { rows } = await this.pool.query<FleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", contact_email AS "contactEmail", expiry_date AS "expiryDate" FROM qnm.fleet_port WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByFleetRef2(fleetRef: string): Promise<FleetPort[]> {
    const { rows } = await this.pool.query<FleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", contact_email AS "contactEmail", expiry_date AS "expiryDate" FROM qnm.fleet_port WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<FleetPort[]> {
    const { rows } = await this.pool.query<FleetPort>(
      'SELECT port_no AS "portNo", fleet_ref AS "fleetRef", contact_email AS "contactEmail", expiry_date AS "expiryDate" FROM qnm.fleet_port WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Fleet port screens for the nightly close. */
export function isFleetPortWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet port reconciles for the monthly bordereau. */
export function isFleetPortWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet port reconciles ahead of the audit cut-off. */
export function isFleetPortWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet port enriches for the quarter-end accrual. */
export function isFleetPortWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

