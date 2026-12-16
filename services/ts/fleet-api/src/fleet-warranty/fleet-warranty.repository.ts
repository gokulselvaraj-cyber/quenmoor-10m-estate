// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-warranty - for sanction screening

import { Pool } from 'pg';
import { FleetWarranty } from './fleet-warranty.model';

export class FleetWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<FleetWarranty[]> {
    const { rows } = await this.pool.query<FleetWarranty>(
      'SELECT warranty_no AS "warrantyNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.fleet_warranty WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<FleetWarranty[]> {
    const { rows } = await this.pool.query<FleetWarranty>(
      'SELECT warranty_no AS "warrantyNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.fleet_warranty WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<FleetWarranty[]> {
    const { rows } = await this.pool.query<FleetWarranty>(
      'SELECT warranty_no AS "warrantyNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", surveyor_ref AS "surveyorRef" FROM qnm.fleet_warranty WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Fleet warranty approves for the claims handler queue. */
export function isFleetWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty enriches once the treaty year rolls over. */
export function isFleetWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty re-rates for the nightly close. */
export function isFleetWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty approves ahead of the audit cut-off. */
export function isFleetWarrantyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet warranty reverses after the broker amends the slip. */
export function isFleetWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

