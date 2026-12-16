// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-accumulation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaFleetAccumulation } from './emea-fleet-accumulation.model';

export class EmeaFleetAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<EmeaFleetAccumulation[]> {
    const { rows } = await this.pool.query<EmeaFleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", quantity AS "quantity" FROM qnm.emea_fleet_accumulation WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaFleetAccumulation[]> {
    const { rows } = await this.pool.query<EmeaFleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", quantity AS "quantity" FROM qnm.emea_fleet_accumulation WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaFleetAccumulation[]> {
    const { rows } = await this.pool.query<EmeaFleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", vessel_name AS "vesselName", quantity AS "quantity" FROM qnm.emea_fleet_accumulation WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea fleet accumulation extracts after the broker amends the slip. */
export function isEmeaFleetAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation screens for the quarter-end accrual. */
export function isEmeaFleetAccumulationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation reports on for sanction screening. */
export function isEmeaFleetAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation reports on so finance can reconcile. */
export function isEmeaFleetAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation approves for the nightly close. */
export function isEmeaFleetAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

