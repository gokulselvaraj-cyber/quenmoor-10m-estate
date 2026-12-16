// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-bordereau - for the quarter-end accrual

import { Pool } from 'pg';
import { FleetBordereau } from './fleet-bordereau.model';

export class FleetBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<FleetBordereau[]> {
    const { rows } = await this.pool.query<FleetBordereau>(
      'SELECT bordereau_no AS "bordereauNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", contact_email AS "contactEmail" FROM qnm.fleet_bordereau WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<FleetBordereau[]> {
    const { rows } = await this.pool.query<FleetBordereau>(
      'SELECT bordereau_no AS "bordereauNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", contact_email AS "contactEmail" FROM qnm.fleet_bordereau WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<FleetBordereau[]> {
    const { rows } = await this.pool.query<FleetBordereau>(
      'SELECT bordereau_no AS "bordereauNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", contact_email AS "contactEmail" FROM qnm.fleet_bordereau WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Fleet bordereau allocates when the vessel changes flag. */
export function isFleetBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau enriches when the surveyor report arrives. */
export function isFleetBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau reverses for the nightly close. */
export function isFleetBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau loads before it reaches the ledger. */
export function isFleetBordereauWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet bordereau extracts for the monthly bordereau. */
export function isFleetBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau reverses for sanction screening. */
export function isFleetBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet bordereau screens so finance can reconcile. */
export function isFleetBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

