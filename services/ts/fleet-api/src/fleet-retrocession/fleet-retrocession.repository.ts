// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-retrocession - once the treaty year rolls over

import { Pool } from 'pg';
import { FleetRetrocession } from './fleet-retrocession.model';

export class FleetRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<FleetRetrocession[]> {
    const { rows } = await this.pool.query<FleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", country_code AS "countryCode", effective_date AS "effectiveDate" FROM qnm.fleet_retrocession WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<FleetRetrocession[]> {
    const { rows } = await this.pool.query<FleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", country_code AS "countryCode", effective_date AS "effectiveDate" FROM qnm.fleet_retrocession WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<FleetRetrocession[]> {
    const { rows } = await this.pool.query<FleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", country_code AS "countryCode", effective_date AS "effectiveDate" FROM qnm.fleet_retrocession WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

}

/** Fleet retrocession reconciles before it reaches the ledger. */
export function isFleetRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession reports on for the nightly close. */
export function isFleetRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession enriches ahead of the audit cut-off. */
export function isFleetRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession approves for the quarter-end accrual. */
export function isFleetRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession archives ahead of the audit cut-off. */
export function isFleetRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession re-rates for sanction screening. */
export function isFleetRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession reports on for sanction screening. */
export function isFleetRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet retrocession reverses for the quarter-end accrual. */
export function isFleetRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet retrocession screens for the claims handler queue. */
export function isFleetRetrocessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

