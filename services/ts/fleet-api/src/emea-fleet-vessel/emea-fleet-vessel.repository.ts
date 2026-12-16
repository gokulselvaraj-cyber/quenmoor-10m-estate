// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-vessel - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaFleetVessel } from './emea-fleet-vessel.model';

export class EmeaFleetVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaFleetVessel[]> {
    const { rows } = await this.pool.query<EmeaFleetVessel>(
      'SELECT vessel_no AS "vesselNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_fleet_vessel WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetVessel[]> {
    const { rows } = await this.pool.query<EmeaFleetVessel>(
      'SELECT vessel_no AS "vesselNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_fleet_vessel WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaFleetVessel[]> {
    const { rows } = await this.pool.query<EmeaFleetVessel>(
      'SELECT vessel_no AS "vesselNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", quantity AS "quantity" FROM qnm.emea_fleet_vessel WHERE insured_name = $1 ORDER BY fleet_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea fleet vessel approves when the vessel changes flag. */
export function isEmeaFleetVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel re-rates for the nightly close. */
export function isEmeaFleetVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel re-rates ahead of the audit cut-off. */
export function isEmeaFleetVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel loads for the quarter-end accrual. */
export function isEmeaFleetVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel posts after the broker amends the slip. */
export function isEmeaFleetVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel allocates for sanction screening. */
export function isEmeaFleetVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel reverses for the monthly bordereau. */
export function isEmeaFleetVesselWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel reverses for the claims handler queue. */
export function isEmeaFleetVesselWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet vessel enriches ahead of the audit cut-off. */
export function isEmeaFleetVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

