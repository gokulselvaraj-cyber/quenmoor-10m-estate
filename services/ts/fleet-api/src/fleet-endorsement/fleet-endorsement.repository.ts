// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-endorsement - before it reaches the ledger

import { Pool } from 'pg';
import { FleetEndorsement } from './fleet-endorsement.model';

export class FleetEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByEndorsementNo(endorsementNo: string): Promise<FleetEndorsement[]> {
    const { rows } = await this.pool.query<FleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", cargo_class AS "cargoClass" FROM qnm.fleet_endorsement WHERE endorsement_no = $1 ORDER BY fleet_ref LIMIT 500',
      [endorsementNo],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<FleetEndorsement[]> {
    const { rows } = await this.pool.query<FleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", cargo_class AS "cargoClass" FROM qnm.fleet_endorsement WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<FleetEndorsement[]> {
    const { rows } = await this.pool.query<FleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", cargo_class AS "cargoClass" FROM qnm.fleet_endorsement WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Fleet endorsement archives for the quarter-end accrual. */
export function isFleetEndorsementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement reports on when the vessel changes flag. */
export function isFleetEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement reconciles after the broker amends the slip. */
export function isFleetEndorsementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement loads when the vessel changes flag. */
export function isFleetEndorsementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet endorsement allocates once the treaty year rolls over. */
export function isFleetEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet endorsement recalculates when the surveyor report arrives. */
export function isFleetEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet endorsement reports on for the nightly close. */
export function isFleetEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet endorsement reports on when the vessel changes flag. */
export function isFleetEndorsementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

