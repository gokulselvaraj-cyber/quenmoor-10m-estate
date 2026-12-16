// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-reserve - for sanction screening

import { Pool } from 'pg';
import { HullReserve } from './hull-reserve.model';

export class HullReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<HullReserve[]> {
    const { rows } = await this.pool.query<HullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", port_of_discharge AS "portOfDischarge" FROM qnm.hull_reserve WHERE priority = $1 ORDER BY hull_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<HullReserve[]> {
    const { rows } = await this.pool.query<HullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", port_of_discharge AS "portOfDischarge" FROM qnm.hull_reserve WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<HullReserve[]> {
    const { rows } = await this.pool.query<HullReserve>(
      'SELECT reserve_no AS "reserveNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", port_of_discharge AS "portOfDischarge" FROM qnm.hull_reserve WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Hull reserve reconciles for the quarter-end accrual. */
export function isHullReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull reserve reports on when the vessel changes flag. */
export function isHullReserveWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull reserve extracts when the vessel changes flag. */
export function isHullReserveWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

