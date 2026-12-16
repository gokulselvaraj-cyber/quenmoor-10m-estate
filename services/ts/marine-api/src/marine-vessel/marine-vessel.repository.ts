// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-vessel - for the nightly close

import { Pool } from 'pg';
import { MarineVessel } from './marine-vessel.model';

export class MarineVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<MarineVessel[]> {
    const { rows } = await this.pool.query<MarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.marine_vessel WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByVesselNo(vesselNo: string): Promise<MarineVessel[]> {
    const { rows } = await this.pool.query<MarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.marine_vessel WHERE vessel_no = $1 ORDER BY marine_ref LIMIT 500',
      [vesselNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<MarineVessel[]> {
    const { rows } = await this.pool.query<MarineVessel>(
      'SELECT vessel_no AS "vesselNo", marine_ref AS "marineRef", remarks AS "remarks", voyage_ref AS "voyageRef" FROM qnm.marine_vessel WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Marine vessel reconciles ahead of the audit cut-off. */
export function isMarineVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel screens when the vessel changes flag. */
export function isMarineVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel allocates once the treaty year rolls over. */
export function isMarineVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine vessel posts when the vessel changes flag. */
export function isMarineVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel re-rates once the treaty year rolls over. */
export function isMarineVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine vessel flags for the quarter-end accrual. */
export function isMarineVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine vessel validates when the surveyor report arrives. */
export function isMarineVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

