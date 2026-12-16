// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-hold - for the claims handler queue

import { Pool } from 'pg';
import { ApacFleetHold } from './apac-fleet-hold.model';

export class ApacFleetHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<ApacFleetHold[]> {
    const { rows } = await this.pool.query<ApacFleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.apac_fleet_hold WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacFleetHold[]> {
    const { rows } = await this.pool.query<ApacFleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.apac_fleet_hold WHERE rate_pct = $1 ORDER BY fleet_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<ApacFleetHold[]> {
    const { rows } = await this.pool.query<ApacFleetHold>(
      'SELECT hold_no AS "holdNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.apac_fleet_hold WHERE surveyor_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac fleet hold validates ahead of the audit cut-off. */
export function isApacFleetHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet hold loads once the treaty year rolls over. */
export function isApacFleetHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet hold extracts before it reaches the ledger. */
export function isApacFleetHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet hold extracts when the vessel changes flag. */
export function isApacFleetHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet hold posts for sanction screening. */
export function isApacFleetHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet hold validates when the vessel changes flag. */
export function isApacFleetHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

