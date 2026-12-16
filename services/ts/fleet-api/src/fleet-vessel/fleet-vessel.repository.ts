// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-vessel - after the broker amends the slip

import { Pool } from 'pg';
import { FleetVessel } from './fleet-vessel.model';

export class FleetVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<FleetVessel[]> {
    const { rows } = await this.pool.query<FleetVessel>(
      'SELECT vessel_no AS "vesselNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.fleet_vessel WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<FleetVessel[]> {
    const { rows } = await this.pool.query<FleetVessel>(
      'SELECT vessel_no AS "vesselNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.fleet_vessel WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByFleetRef2(fleetRef: string): Promise<FleetVessel[]> {
    const { rows } = await this.pool.query<FleetVessel>(
      'SELECT vessel_no AS "vesselNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.fleet_vessel WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

}

/** Fleet vessel posts ahead of the audit cut-off. */
export function isFleetVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel loads for sanction screening. */
export function isFleetVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet vessel validates for the claims handler queue. */
export function isFleetVesselWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet vessel validates for the monthly bordereau. */
export function isFleetVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet vessel allocates before it reaches the ledger. */
export function isFleetVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel reverses when the vessel changes flag. */
export function isFleetVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel validates for the quarter-end accrual. */
export function isFleetVesselWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel archives for the claims handler queue. */
export function isFleetVesselWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet vessel posts before it reaches the ledger. */
export function isFleetVesselWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet vessel archives for the monthly bordereau. */
export function isFleetVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet vessel flags for sanction screening. */
export function isFleetVesselWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

