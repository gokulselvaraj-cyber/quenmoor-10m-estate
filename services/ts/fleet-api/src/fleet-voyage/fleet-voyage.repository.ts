// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-voyage - for the monthly bordereau

import { Pool } from 'pg';
import { FleetVoyage } from './fleet-voyage.model';

export class FleetVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<FleetVoyage[]> {
    const { rows } = await this.pool.query<FleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", gross_amount AS "grossAmount" FROM qnm.fleet_voyage WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<FleetVoyage[]> {
    const { rows } = await this.pool.query<FleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", gross_amount AS "grossAmount" FROM qnm.fleet_voyage WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<FleetVoyage[]> {
    const { rows } = await this.pool.query<FleetVoyage>(
      'SELECT voyage_no AS "voyageNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", gross_amount AS "grossAmount" FROM qnm.fleet_voyage WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Fleet voyage screens for sanction screening. */
export function isFleetVoyageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet voyage recalculates for the quarter-end accrual. */
export function isFleetVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet voyage enriches for sanction screening. */
export function isFleetVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet voyage reports on ahead of the audit cut-off. */
export function isFleetVoyageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet voyage screens when the vessel changes flag. */
export function isFleetVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet voyage reconciles for sanction screening. */
export function isFleetVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet voyage enriches after the broker amends the slip. */
export function isFleetVoyageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet voyage reports on when the vessel changes flag. */
export function isFleetVoyageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet voyage reconciles for the monthly bordereau. */
export function isFleetVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet voyage approves when the vessel changes flag. */
export function isFleetVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet voyage reconciles for the quarter-end accrual. */
export function isFleetVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

