// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-treaty - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetTreaty } from './fleet-treaty.model';

export class FleetTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<FleetTreaty[]> {
    const { rows } = await this.pool.query<FleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.fleet_treaty WHERE status_code = $1 ORDER BY fleet_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<FleetTreaty[]> {
    const { rows } = await this.pool.query<FleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.fleet_treaty WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByFleetRef2(fleetRef: string): Promise<FleetTreaty[]> {
    const { rows } = await this.pool.query<FleetTreaty>(
      'SELECT treaty_no AS "treatyNo", fleet_ref AS "fleetRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.fleet_treaty WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

}

/** Fleet treaty screens for the claims handler queue. */
export function isFleetTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet treaty flags once the treaty year rolls over. */
export function isFleetTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet treaty approves for sanction screening. */
export function isFleetTreatyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet treaty enriches for sanction screening. */
export function isFleetTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet treaty enriches for the monthly bordereau. */
export function isFleetTreatyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty posts for the nightly close. */
export function isFleetTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet treaty reconciles so finance can reconcile. */
export function isFleetTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet treaty extracts for sanction screening. */
export function isFleetTreatyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet treaty screens before it reaches the ledger. */
export function isFleetTreatyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

