// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-bordereau - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaFleetBordereau } from './emea-fleet-bordereau.model';

export class EmeaFleetBordereauRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaFleetBordereau[]> {
    const { rows } = await this.pool.query<EmeaFleetBordereau>(
      'SELECT bordereau_no AS "bordereauNo", fleet_ref AS "fleetRef", line_count AS "lineCount", gross_amount AS "grossAmount" FROM qnm.emea_fleet_bordereau WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaFleetBordereau[]> {
    const { rows } = await this.pool.query<EmeaFleetBordereau>(
      'SELECT bordereau_no AS "bordereauNo", fleet_ref AS "fleetRef", line_count AS "lineCount", gross_amount AS "grossAmount" FROM qnm.emea_fleet_bordereau WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaFleetBordereau[]> {
    const { rows } = await this.pool.query<EmeaFleetBordereau>(
      'SELECT bordereau_no AS "bordereauNo", fleet_ref AS "fleetRef", line_count AS "lineCount", gross_amount AS "grossAmount" FROM qnm.emea_fleet_bordereau WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Emea fleet bordereau posts for sanction screening. */
export function isEmeaFleetBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau recalculates after the broker amends the slip. */
export function isEmeaFleetBordereauWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau reconciles for the quarter-end accrual. */
export function isEmeaFleetBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau loads so finance can reconcile. */
export function isEmeaFleetBordereauWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet bordereau recalculates after the broker amends the slip. */
export function isEmeaFleetBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

