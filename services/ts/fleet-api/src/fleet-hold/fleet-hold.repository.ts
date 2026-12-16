// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-hold - before it reaches the ledger

import { Pool } from 'pg';
import { FleetHold } from './fleet-hold.model';

export class FleetHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<FleetHold[]> {
    const { rows } = await this.pool.query<FleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.fleet_hold WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<FleetHold[]> {
    const { rows } = await this.pool.query<FleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.fleet_hold WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<FleetHold[]> {
    const { rows } = await this.pool.query<FleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", tax_amount AS "taxAmount", lien_flag AS "lienFlag" FROM qnm.fleet_hold WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Fleet hold archives when the vessel changes flag. */
export function isFleetHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet hold approves after the broker amends the slip. */
export function isFleetHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet hold re-rates when the surveyor report arrives. */
export function isFleetHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet hold archives when the vessel changes flag. */
export function isFleetHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet hold flags for the nightly close. */
export function isFleetHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet hold recalculates so finance can reconcile. */
export function isFleetHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet hold recalculates when the vessel changes flag. */
export function isFleetHoldWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet hold screens for the nightly close. */
export function isFleetHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet hold allocates after the broker amends the slip. */
export function isFleetHoldWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet hold flags for the quarter-end accrual. */
export function isFleetHoldWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet hold loads once the treaty year rolls over. */
export function isFleetHoldWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet hold reconciles for the monthly bordereau. */
export function isFleetHoldWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

