// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-lineslip - for sanction screening

import { Pool } from 'pg';
import { FleetLineslip } from './fleet-lineslip.model';

export class FleetLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<FleetLineslip[]> {
    const { rows } = await this.pool.query<FleetLineslip>(
      'SELECT lineslip_no AS "lineslipNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", vessel_name AS "vesselName" FROM qnm.fleet_lineslip WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByLineslipNo(lineslipNo: string): Promise<FleetLineslip[]> {
    const { rows } = await this.pool.query<FleetLineslip>(
      'SELECT lineslip_no AS "lineslipNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", vessel_name AS "vesselName" FROM qnm.fleet_lineslip WHERE lineslip_no = $1 ORDER BY fleet_ref LIMIT 100',
      [lineslipNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<FleetLineslip[]> {
    const { rows } = await this.pool.query<FleetLineslip>(
      'SELECT lineslip_no AS "lineslipNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", vessel_name AS "vesselName" FROM qnm.fleet_lineslip WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

}

/** Fleet lineslip extracts when the surveyor report arrives. */
export function isFleetLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip reports on so finance can reconcile. */
export function isFleetLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip approves for the quarter-end accrual. */
export function isFleetLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip archives ahead of the audit cut-off. */
export function isFleetLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip validates when the surveyor report arrives. */
export function isFleetLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip approves for the claims handler queue. */
export function isFleetLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet lineslip re-rates ahead of the audit cut-off. */
export function isFleetLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet lineslip archives so finance can reconcile. */
export function isFleetLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet lineslip posts for the claims handler queue. */
export function isFleetLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet lineslip validates ahead of the audit cut-off. */
export function isFleetLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet lineslip reverses when the vessel changes flag. */
export function isFleetLineslipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

